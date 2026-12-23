"""neq.py KDIR : every copy that differs from retail at its home (one.py's NEQ lines) in every kit row object KDIR/no; '=HEAD' when HEAD's object KDIR/hh lists the same"""
import sys,os,re,subprocess
from concurrent.futures import ThreadPoolExecutor
K=sys.argv[1]; W='LANEROOT/p9_b7/hw/'; PK=W+'tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'; IX='SCRATCH/leafix_%d.tsv'%os.getpid(); env=dict(os.environ,FABLE_ROOT=W,PK_LEAF_INDEX=IX)   # one index per run
A=[a for a in open(K+'/A.txt').read().split()]
def leaf(p):
    m=re.search(r'^// *Leaf: *(\S+)',open(p,errors='replace').read(),re.M) if os.path.exists(p) else None
    return m[1] if m else ''
def neq(o,a,l):
    if not os.path.exists(o): return None
    r=subprocess.run(['nice','python3','-I','-B',PK,o,a]+(['--leaf='+l] if l else []),capture_output=True,text=True,env=env,cwd=W).stdout; D={}
    for x in r.splitlines():
        q=x.split()
        if len(q)>7 and q[0]=='NEQ': D[q[-1]]=(q[2],q[4],q[5],q[7])
    return D
def one(a):
    n=neq(K+'/no/%s.obj'%a,a,leaf(K+'/p/%s.cpp'%a)); h=neq(K+'/hh/%s.obj'%a,a,leaf(K+'/hd/%s.head.cpp'%a))
    if n is None: return ['%s NO OBJECT'%a]
    return ['%s home %s %s %s bytes %s %s %s'%(a,v[0],v[1],v[2],v[3],'?' if h is None else '=HEAD' if k in h and h[k][2]==v[2] else 'NEW',k) for k,v in n.items() if v[0]!=a]
with ThreadPoolExecutor(3) as x:
    for r in x.map(one,A):
        for l in r: print(l)
if os.path.exists(IX): os.remove(IX)
