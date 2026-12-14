# names.py <root> <objdir> addr... : every relocation of each row's leaf -> (symbol, retail target); compare the symbol with the table spellings at that
# target (reloc_bindings.tsv of <root>) and with the target row's own self symbol (self_symbols.tsv, last line wins). Prints one line per pair.
import sys,os,re,io,contextlib
root=sys.argv[1]; objdir=sys.argv[2]; os.environ['FABLE_ROOT']=root
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V, reloc_identity as R
A=re.compile(r'\?A0x[0-9a-f]{8}')
selfs={}
for l in open(root+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t'); selfs[q[0]]=q[1]
bind={}
for l in open(root+'/rebuild/oracles/reloc_bindings.tsv',errors='replace').read().splitlines():
    q=l.split('\t')
    if len(q)>=3: bind.setdefault(q[1],{}).setdefault(q[0],set()).add(q[2])
cat={}
for l in open(root+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[q[0]]=q
ps=open(root+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
def nameset(f):
    return set(x for l in open('/home/user/FableDecomp/ghidra_out/'+f,errors='replace') if not l.startswith('#') for x in l.rstrip('\n').split('\t')[:2])
PD={'E':nameset('egor_pdb_names.tsv'),'F':nameset('fablewin_pdb_names.tsv'),'D':nameset('egod_carved_names.tsv')}
def selfof(t):
    if t in ent:
        try:
            m=re.search(r'^//\s*Leaf:\s*(\?\S+)',open(root+'/rebuild/src/compiled/'+ent[t]['Source'],errors='replace').read(),re.M)
            if m: return m.group(1)
        except OSError: pass
    return selfs.get(t,'')
print('row\tsymbol\ttarget\tpdb\tverdict\tdetail')
for a in sys.argv[3:]:
    obj=f'{objdir}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; src=open(root+'/rebuild/src/compiled/'+ent[a]['Source']).read()
    m=re.search(r'^//\s*Leaf:\s*(\?\S+)',src,re.M); leaf=m.group(1) if m else selfs.get(a,''); retail=bytes.fromhex(cat[a][3])
    with contextlib.redirect_stdout(io.StringIO()):
        hard,warn,pairs=R.check(root,V.OBJDUMP,obj,leaf,a,retail)
    for h in hard: print(f'{a}\t-\t-\tHARD\t{h}')
    for w in warn: print(f'{a}\t-\t-\tWARN\t{w}')
    for sym,tgt in sorted(set((p[2],p[3]) for p in pairs)):
        t=tgt if isinstance(tgt,str) else '%08x'%tgt; v=[]; 
        sp=bind.get(t,{}); others=[s for s in sp if A.sub('?A0x',s)!=A.sub('?A0x',sym)]
        sf=selfof(t)
        if sf and A.sub('?A0x',sf)!=A.sub('?A0x',sym): v.append('SELF_DIFFERS '+sf)
        pdb=''.join(k for k in 'EFD' if sym in PD[k]) or '-'
        if others: v.append('TABLE_OTHER '+' | '.join(f'{s} <- {",".join(sorted(sp[s]))}' for s in others))
        if sym not in sp: v.append('NEW_BINDING')
        print(f'{a}\t{sym}\t{t}\t{pdb}\t{"OK" if not v else "CHECK"}\t{" ; ".join(v)}')
