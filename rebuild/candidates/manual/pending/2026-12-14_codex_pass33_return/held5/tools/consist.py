# consist.py <root> <objdir> <out.tsv> addr... : one-address-one-name check over a staged landing. For every staged row: its own symbol (the defined
# function its Leaf names) and each (symbol, retail target) relocation pair of that function. Then per target: the staged self (if the target is a
# staged row), the staged binders' spellings, and the spellings other (not staged) landed callers bind in reloc_bindings.tsv / self_symbols.tsv.
import sys,os,re,io,contextlib,collections
root,objdir,out=sys.argv[1:4]; addrs=sys.argv[4:]; os.environ['FABLE_ROOT']=root
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V, reloc_identity as R
SELFS={}
for _l in open('/home/user/FableDecomp/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    _q=_l.split('\t'); SELFS[_q[0]]=_q[1]
if os.environ.get('RELOC_NEW'):
    import importlib.util; sp=importlib.util.spec_from_file_location('rn',os.environ['RELOC_NEW']); R=importlib.util.module_from_spec(sp); sp.loader.exec_module(R)
A=re.compile(r'\?A0x[0-9a-f]{8}')
cat={}
for l in open(root+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[q[0]]=q
ps=open(root+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
selfs={}
for l in open(root+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t'); selfs[q[0]]=q[1]
def landed_self(t):
    if t in ent:
        try:
            m=re.search(r'^//\s*Leaf:\s*(\?\S+)',open(root+'/rebuild/src/compiled/'+ent[t]['Source'],errors='replace').read(),re.M)
            if m: return m.group(1)
        except OSError: pass
    return selfs.get(t,'')
bind=collections.defaultdict(lambda: collections.defaultdict(set))
for l in open(root+'/rebuild/oracles/reloc_bindings.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>=3: bind[q[1]][q[0]].add(q[2])
staged_self={}; staged_bind=collections.defaultdict(lambda: collections.defaultdict(set)); warn=[]
for a in addrs:
    obj=f'{objdir}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; src=open(root+'/rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read()
    m=re.search(r'^//\s*Leaf:\s*(\?\S+)',src,re.M); leaf=m.group(1) if m else SELFS[a]; _,syms=R.coff_read(obj)
    defs=[s['name'] for s in syms.values() if s['type']==0x20 and s['sec']>0 and (s['name']==leaf or (not leaf.startswith('?') and ('?'+leaf+'@' in s['name'] or s['name'].startswith('??') and leaf in s['name'])))]
    full=leaf if leaf.startswith('?') else (defs[0] if len(defs)==1 else leaf)
    staged_self[a]=full; retail=bytes.fromhex(cat[a][3])
    with contextlib.redirect_stdout(io.StringIO()): hard,w,pairs=R.check(root,V.OBJDUMP,obj,full,a,retail)
    for x in hard: warn.append(f'{a}\tHARD\t{x}')
    for x in w: warn.append(f'{a}\tWARN\t{x}')
    for p in pairs: staged_bind['%08x'%p[3] if not isinstance(p[3],str) else p[3]][p[2]].add(a)
L=['target\tcatalog_name\tverdict\tstaged_self\tstaged_binders\tother_landed_spellings']
for t in sorted(set(staged_bind)|set(staged_self)):
    ss=staged_self.get(t,''); sb=staged_bind.get(t,{}); names=set(A.sub('?A0x',x) for x in sb)
    if ss: names.add(A.sub('?A0x',ss))
    others={s:c-set(addrs) for s,c in bind.get(t,{}).items()}; others={s:c for s,c in others.items() if c and A.sub('?A0x',s) not in names}
    ls=landed_self(t) if t not in staged_self else ''
    if ls and A.sub('?A0x',ls) not in names: others[ls+' (self)']={t}
    v='OK' if len(names)<=1 and not others else ('STAGED_SPLIT' if len(names)>1 else 'OTHER_CALLERS_DIFFER')
    L.append('\t'.join([t,cat[t][1] if t in cat else '-',v,ss,' | '.join(f'{s} <- {",".join(sorted(c))}' for s,c in sorted(sb.items())),' | '.join(f'{s} <- {",".join(sorted(c))}' for s,c in sorted(others.items()))]))
open(out,'w').write('\n'.join(L)+'\n'); open(out+'.warn','w').write('\n'.join(warn)+'\n')
import collections as C; print(C.Counter(l.split('\t')[2] for l in L[1:])); print(len(warn),'warnings')
