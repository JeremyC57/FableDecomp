# tables.py <root> <objdir> <out TABLE_EDITS.tsv> --remove 'symbol<TAB>target<TAB>address' ... -- addr... :
# emulate the lander's table step on the sandbox root: drop the named stale reloc_bindings lines, append each row's new (symbol,target) pairs
# (new symbols only, as reloc_identity.record_bindings does) and one self_symbols line per row (symbol = the row's `// Leaf:`).
import sys,os,re,io,contextlib
root,objdir,out=sys.argv[1:4]; rest=sys.argv[4:]; i=rest.index('--'); rem=[r for r in rest[:i] if r!='--remove']; addrs=rest[i+1:]
os.environ['FABLE_ROOT']=root; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V, reloc_identity as R
bp=root+'/rebuild/oracles/reloc_bindings.tsv'; L=open(bp,encoding='utf-8',newline='').read().split('\n'); log=[]
for r in rem:
    assert r in L, r; L.remove(r); log.append('reloc_bindings\tremove\t'+r)
have=set(l.split('\t')[0] for l in L)
cat={}
for l in open(root+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[q[0]]=q
ps=open(root+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
sp=root+'/rebuild/oracles/self_symbols.tsv'; SL=open(sp).read().rstrip('\n').split('\n')
if L[-1]=='': L.pop()
for a in addrs:
    obj=f'{objdir}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; src=open(root+'/rebuild/src/compiled/'+ent[a]['Source']).read()
    leaf=re.search(r'^//\s*Leaf:\s*(\S+)',src,re.M).group(1); retail=bytes.fromhex(cat[a][3])
    with contextlib.redirect_stdout(io.StringIO()): hard,warn,pairs=R.check(root,V.OBJDUMP,obj,leaf,a,retail)
    assert not hard,(a,hard)
    for sym,t in sorted(set((p[2],p[3]) for p in pairs)):
        if sym not in have:
            l=f'{sym}\t{t:08x}\t{a}'; L.append(l); have.add(sym); log.append('reloc_bindings\tadd\t'+l)
    st='MATCH' if True else ''
    l=f'{a}\t{leaf}\tGRADED\t{leaf}'; SL.append(l); log.append('self_symbols\tappend\t'+l)
open(bp,'w',encoding='utf-8',newline='').write('\n'.join(L)+'\n'); open(sp,'w').write('\n'.join(SL)+'\n')
open(out,'w').write('table\taction\tsymbol_or_address\ttarget_or_symbol\taddress_or_status\tleaf\n'+'\n'.join(log)+'\n'); print(len(log),'edits')
