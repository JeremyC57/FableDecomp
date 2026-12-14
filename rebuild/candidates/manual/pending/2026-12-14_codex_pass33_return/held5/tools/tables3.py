# tables3.py <root> <objdir> <out TABLE_EDITS.tsv> <grade.log> addr... [-- census addr...] : emulate the lander's table step for an in-place landing on the sandbox root.
#  reloc_bindings.tsv: a line whose witness is a staged row is removed when that row no longer binds that symbol at that target (the row was
#  respelled), unless a census row (a landed row outside the landing, compiled as it stands) still binds it: then the line is rewitnessed to it; then each staged row's (symbol, target) pairs are appended for symbols the table does not hold (reloc_identity.record_bindings).
#  self_symbols.tsv: one appended line per staged row (address, graded symbol, grade, leaf).
# RELOC_NEW=<patched reloc_identity.py> uses the patched relocation reader (held5/relocfix).
import sys,os,re,io,contextlib
root,objdir,out,glog=sys.argv[1:5]; rest=sys.argv[5:]
addrs=rest[:rest.index('--')] if '--' in rest else rest; census=rest[rest.index('--')+1:] if '--' in rest else []
os.environ['FABLE_ROOT']=root; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V, reloc_identity as R
SELFS={}
for _l in open('/home/user/FableDecomp/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    _q=_l.split('\t'); SELFS[_q[0]]=_q[1]
if os.environ.get('RELOC_NEW'):
    import importlib.util; sp=importlib.util.spec_from_file_location('rn',os.environ['RELOC_NEW']); R=importlib.util.module_from_spec(sp); sp.loader.exec_module(R)
st={}
for l in open(glog):
    m=re.match(r'([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH)\S*\s+PASS',l)
    if m: st[m.group(1)]=m.group(2)
bp=root+'/rebuild/oracles/reloc_bindings.tsv'; L=open(bp,encoding='utf-8',newline='').read().split('\n')
if L[-1]=='': L.pop()
cat={}
for l in open(root+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[q[0]]=q
ps=open(root+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
pairs={}; leafs={}; cpairs={}
for a in addrs+census:
    obj=f'{objdir}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; src=open(root+'/rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read()
    m=re.search(r'^//\s*Leaf:\s*(\?\S+)',src,re.M); leaf=m.group(1) if m else SELFS[a]; retail=bytes.fromhex(cat[a][3])
    if a in addrs: leafs[a]=leaf
    with contextlib.redirect_stdout(io.StringIO()): hard,warn,pp=R.check(root,V.OBJDUMP,obj,leaf,a,retail)
    if a in census:
        for p in pp: cpairs.setdefault((p[2],'%08x'%p[3]),[]).append(a)
        continue
    assert not hard,(a,hard)
    assert not any('RELOC_UNCHECKED' in w or 'RELOC_CONFLICT' in w for w in warn),(a,warn)
    pairs[a]=sorted(set((p[2],'%08x'%p[3]) for p in pp))
log=[]; keep=[]
for l in L:
    q=l.split('\t')
    if len(q)>=3 and q[2] in pairs and (q[0],q[1]) not in pairs[q[2]]:
        if (q[0],q[1]) in cpairs:
            w=sorted(cpairs[(q[0],q[1])])[0]; keep.append(f'{q[0]}\t{q[1]}\t{w}'); log.append('reloc_bindings\trewitness\t'+l+'\t-> '+w)
        else: log.append('reloc_bindings\tremove\t'+l)
    else: keep.append(l)
have=set(l.split('\t')[0] for l in keep)
for a in addrs:
    for sym,t in pairs[a]:
        if sym not in have:
            l=f'{sym}\t{t}\t{a}'; keep.append(l); have.add(sym); log.append('reloc_bindings\tadd\t'+l)
sp=root+'/rebuild/oracles/self_symbols.tsv'; SL=open(sp).read().rstrip('\n').split('\n')
for a in addrs:
    l=f'{a}\t{leafs[a]}\t{st[a]}\t{leafs[a]}'; SL.append(l); log.append('self_symbols\tappend\t'+l)
open(bp,'w',encoding='utf-8',newline='').write('\n'.join(keep)+'\n'); open(sp,'w').write('\n'.join(SL)+'\n')
open(out,'w').write('table\taction\tsymbol_or_address\ttarget_or_symbol\twitness_or_grade\tleaf\n'+'\n'.join(log)+'\n')
import collections; print(collections.Counter(tuple(l.split('\t')[:2]) for l in log))
