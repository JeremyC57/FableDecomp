"""table.py: one line per listed copy from the baseline objects: function, home, row, verdict (BYTES/NAMES/EQ/ABSENT), sizes, copy's calls, home's calls -> ../tmp/copies.tsv; counts must equal the list."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
import pickle
from collections import Counter
C={}
def fs(a):
    if a not in C:
        try: C[a]=funcs(opath(a))
        except FileNotFoundError: C[a]=None
    return C[a]
K=Counter(); g=open(ME+'/tmp/copies.tsv','w')
for r in rows():
    h=fs(r[2]); hf=h and h.get(r[1]); k=Counter()
    for a in r[5].split():
        f=fs(a); x=f and f.get(r[1])
        v='NOBUILD' if f is None else 'ABSENT' if x is None else 'HOME_WITHOUT' if not hf else verdict(x,hf); k[v]+=1; K[v]+=1
        g.write('\t'.join([r[1],r[2],a,v,str(x.n if x else ''),str(hf.n if hf else ''),hashlib.md5(x.masked).hexdigest()[:6] if x else '',' '.join(y[2] for y in x.rel) if x else '',' '.join(y[2] for y in hf.rel) if hf else '',CAT[a][1] if a in CAT else '']) +'\n')
    if (k['BYTES'],k['NAMES'])!=(int(r[3]),int(r[4])): print('differs from list',r[1][:80],r[2],r[3],r[4],dict(k))
print(K,sum(K.values()))
