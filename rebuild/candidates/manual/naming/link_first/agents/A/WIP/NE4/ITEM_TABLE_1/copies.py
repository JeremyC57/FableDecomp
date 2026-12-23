"""copies.py OBJDIR SUFFIX : every copy of the five/six destructor homes, in the kit's objects (new names) and in the landed rows outside the kit (any name the tables bind to the address), compared with the home by comdat_cmp"""
import os,sys,glob,re,subprocess
W=os.environ['W']; os.chdir(W); S=os.environ['S']; T='tools/decomp_pipeline/linux_lane/lane_tools/'; O,X=sys.argv[1:3]
E=os.environ['KEEP']+'/ITEM_TABLE_1/'; rows=set(open(E+'rows.txt').read().split())|{'012129f0'}
HM={'00c1ed80':'??1CItem@@UAE@XZ','00c1edb0':'??1CItemTable@@UAE@XZ','00c1f540':'??1CSingleItemTable@@UAE@XZ','00c1fea0':'??1CHashedItem@@UAE@XZ','00c1fef0':'??1CKeyedItem@@UAE@XZ','00c202f0':'??1CNamedItem@@UAE@XZ'}
git=lambda p: subprocess.run(['git','show','HEAD:'+p],capture_output=True,text=True,errors='replace').stdout
old={a:{n} for a,n in HM.items()}
for p in ('rebuild/oracles/self_symbols.tsv','rebuild/oracles/reloc_bindings.tsv'):
    for l in git(p).splitlines():
        q=l.split('\t')
        if len(q)<2: continue
        a,s=(q[0],q[1]) if 'self' in p else (q[1],q[0])
        if a in old and s.startswith('??1'): old[a].add(s)
for l in open(E+'HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    for a,n in HM.items():
        if len(q)>2 and q[2]==n and q[1].startswith('??1') and not q[1].startswith('??1T@'): old[a].add(q[1])
old['00c1ed80'].add('??1CVtable_012b3420@@UAE@XZ'); old['00c1edb0'].add('??1CVtable_012b3444@@UAE@XZ')
D={}
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]; t=e.stat().st_mtime
    if a not in D or D[a][0]<t: D[a]=(t,e.path)
def nm(o): return {l.split()[-1] for l in subprocess.run(['llvm-nm','--defined-only',o],capture_output=True,text=True).stdout.splitlines() if l.strip()}
kit={r:O+'/%s%s'%(r,X) for r in sorted(rows)}; kd={r:nm(o) for r,o in kit.items()}
for a,n in HM.items():
    h=kit[a]; c=[r for r in kd if n in kd[r] and r!=a]; bad=[r for r in c if subprocess.run([sys.executable,T+'coordinator/kit/comdat_cmp.py',n,h,kit[r]],capture_output=True).returncode]
    out=[]
    for r,(t,p) in sorted(D.items()):
        if r in rows: continue
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if q[0]=='D' and len(q)>1 and q[1] in old[a]: out.append((r,q[1]))
    print(a,n,'| kit copies',len(c),c,'different',bad,'| names',sorted(old[a]-{n}),'| landed definers outside the kit',out)
