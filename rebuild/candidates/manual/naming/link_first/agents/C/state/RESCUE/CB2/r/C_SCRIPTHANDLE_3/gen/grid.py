"""grid.py ADDR.. : every text of var/ADDR.*.cpp (first line `//@ FLAGS`) compiled in the HEAD tree; own function against cmp/ADDR.head.obj. Prints EQUAL or the first differing references."""
import sys,os,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; K='C_SCRIPTHANDLE_3'; rows=sys.argv[1:]; R=f'{S}/lanes/CB2/r/{K}'
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
from concurrent.futures import ThreadPoolExecutor
P_,_=C.CP.pairs(G,os.environ['CENSUS_CACHE'],addrs=set(rows),ent=C.ent); lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G); m=lambda v:(v[0],v[3],[q[0] for q in v[4]])
def one(x):
    a,p=x; fl=open(p).readline()[3:].split(); ob=p[:-4]+'.obj'
    if os.path.exists(ob): os.remove(ob)
    r=subprocess.run(['python3','-I',C.CC,p,ob]+fl+['-IZ:%s/inc'%R]+os.environ.get('X2','').split(),capture_output=True,text=True,cwd=G,env=env,timeout=300)
    n=os.path.basename(p)[9:-4]
    if not os.path.exists(ob): return a,n,'COMPILE '+(' | '.join(q[-170:] for q in (r.stdout+r.stderr).split('\n') if 'error' in q)[:500] or (r.stdout+r.stderr)[-300:])
    Q=C.sect(ob); o=OWN[a]; eq=[lead(k) for k,v in Q.items() if k[1].startswith('.text') and m(v)==m(o)]
    if eq: return a,n,'EQUAL '+str(eq[0])[:90]
    c=[v for k,v in Q.items() if k[1].startswith('.text') and (lead(k)==LEAD[a] or '?Main@' in str(lead(k)))]
    return a,n,'DIFF %d of %d'%(c[0][0] if c else -1,o[0])
OWN={};LEAD={};J=[]
for a in rows:
    X=C.sect(C.cc(a,'head')); LEAD[a]=C.N(P_.get(a+'#self')); OWN[a]=[v for k,v in X.items() if k[1].startswith('.text') and lead(k)==LEAD[a]][0]
    J+=[(a,p) for p in sorted(glob.glob(R+'/var/%s.*.cpp'%a))]
with ThreadPoolExecutor(2) as ex:
    for r in ex.map(one,J): print(*r,flush=True)
