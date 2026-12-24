"""definers.py SYMBOL.. : rows whose newest orphan-cache entry names the symbol (D/U kind as stored); read-only"""
import os,sys,collections
C=os.environ['S']+'/orphan_cache'; want=set(sys.argv[1:]); new={}
for e in os.scandir(C):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in new or new[a][0]<m: new[a]=(m,e.path)
H=collections.defaultdict(lambda: collections.defaultdict(set))
for a,(m,p) in new.items():
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1] in want: H[q[1]][q[0]].add(a)
print(len(new),'rows')
for s in want:
    for k,v in H[s].items(): print(s,k,len(v),' '.join(sorted(v)))
