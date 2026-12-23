"""clusters.py [N [first]]: for the N functions with most copies: the distinct texts of the copies over the baseline objects (sizes, call list, how many rows), next to the home's."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
from collections import defaultdict
import hashlib
N=int(sys.argv[1]) if len(sys.argv)>1 else 20; F0=int(sys.argv[2]) if len(sys.argv)>2 else 0
cache={}
def fs(a):
    p=opath(a)
    if not os.path.exists(p): return None
    if a not in cache:
        cache[a]=funcs(p)
    return cache[a]
for r in rows()[F0:F0+N]:
    h=fs(r[2]); hf=h.get(r[1]) if h else None
    print('\n##',r[1][:150],r[2],'listed',r[3],r[4]); 
    if hf: print('   HOME sel',hf.sel,hf.n,[x[2][:60] for x in hf.rel])
    else: print('   HOME', 'object without it' if h else 'not built')
    G=defaultdict(list); miss=0; absent=0
    for a in r[5].split():
        f=fs(a)
        if f is None: miss+=1; continue
        if r[1] not in f: absent+=1; continue
        x=f[r[1]]; G[(x.n,hashlib.md5(x.masked).hexdigest()[:6],tuple(y[2] for y in x.rel),hf and verdict(x,hf))].append(a)
    print('   not built',miss,'absent',absent)
    for k,v in sorted(G.items(),key=lambda x:-len(x[1])): print('  %4d  %d %s %s %s   e.g. %s'%(len(v),k[0],k[1],k[3],[y[:60] for y in k[2]],' '.join(v[:4])))
