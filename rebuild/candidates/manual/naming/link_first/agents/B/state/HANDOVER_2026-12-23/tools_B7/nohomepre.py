# nohomepre.py KDIR [BOOKTSV] : step 5's no-home check on the trial objects (KDIR/no, KDIR/hh): pick-any copies without an address that the row's own function reaches (stored class tables followed), gained or changed against HEAD
import sys,os,re,subprocess
from concurrent.futures import ThreadPoolExecutor
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; H=B+'hw/'; L='tools/decomp_pipeline/linux_lane/lane_tools/'; env=dict(os.environ,FABLE_ROOT=B+'hw')
bk='SCRATCH/nh_%s.tsv'%sys.argv[1]; t=open(H+'rebuild/oracles/nohome_copies.tsv',encoding='utf-8').read().rstrip('\n')+'\n'
if os.path.exists(K+'NOHOME_BOOK.tsv'): t+=open(K+'NOHOME_BOOK.tsv').read().split('\n',1)[1]
open(bk,'w',encoding='utf-8').write(t)
S={l.split('\t')[0]:l.split('\t')[1] for l in open(H+'rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
new={}; old={}
for l in open(K+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3:
        new[q[2]]=q[3]
        if q[0]==q[3]: old[q[0]]=(q[1],q[2])
def run(d,a,leaf):
    r=subprocess.run(['nice','python3','-I','-B',L+'pk_all/pk_all.py',K+d+'/%s.obj'%a,a,'--leaf='+leaf,'--tsv','--nohome='+bk,'--reach-vtables'],capture_output=True,text=True,cwd=H,env=env).stdout
    return [q for q in (l.split('\t') for l in r.split('\n')) if len(q)>8 and q[4]=='pickany']
def one(a):
    f=K+'p/%s.cpp'%a; z=re.search(r'^\s*// Leaf: (\S+)',open(f,errors='replace').read(),re.M); lf=z[1] if z else old.get(a,(0,S.get(a,'')))[1]
    n=run('no',a,lf); h={q[-1] for q in run('hh',a,old.get(a,(S.get(a,''),0))[0])}; O=[]
    for q in n:
        if not (q[0]=='NOADDR' or q[0].startswith('NOHOME_')) or 'y' not in (q[7],q[8]) or q[-1] in new: continue
        s=q[-1]; same=False
        if s in h: same=subprocess.run(['python3',L+'coordinator/kit/comdat_cmp.py',s,K+'hh/%s.obj'%a,K+'no/%s.obj'%a],capture_output=True,text=True,cwd=H).stdout.strip().endswith('IDENTICAL')
        if q[0]!='NOHOME_EQ' and not same: O.append('STOP %s %s %s %s %s'%(sys.argv[1],a,q[0],q[5],s))
    return O
R=[]
with ThreadPoolExecutor(2) as x:
    for o in x.map(one,open(K+'A.txt').read().split()): R+=o
print('\n'.join(R+['NOHOMEPRE %s %d'%(sys.argv[1],len(R))]))
