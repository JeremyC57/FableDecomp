# databind.py LO HI: names bound in [LO,HI), the retail rows that refer to the address, and the sources that hold the name
import sys,os,re,subprocess
A=[int(x,16) for x in sys.argv[1:3]]; sys.argv=['x']; sys.path.insert(0,os.environ['L'])
from tiers import *
N={}
for l in open(os.environ['W']+'/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2:
        try: v=int(p[1],16)
        except ValueError: continue
        if A[0]<=v<A[1]: N.setdefault(v,[]).append((p[0],p[2]))
R={}
for v in range(A[0],A[1]):
    for nm,y in absrefs(v):
        if nm=='.text':
            r=fn(y); R.setdefault(v,[]); 
            if r not in R[v]: R[v].append(r)
for v in sorted(set(N)|set(R)):
    print('%08x'%v,' '.join(r+('' if r in claims else '*') for r in R.get(v,[])))
    for s,w in N.get(v,[]): print('      ',s,'@',w)
