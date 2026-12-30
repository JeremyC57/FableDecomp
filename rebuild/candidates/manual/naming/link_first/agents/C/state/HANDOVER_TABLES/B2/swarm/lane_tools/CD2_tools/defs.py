# defs.py TEXT...: rows whose newest symbol cache entry ($S/orphan_cache and, where a row is missing there, $S/census/cache is not read) defines (D) or refers to (U) a name that starts with TEXT
import os,sys,re
C=os.environ['S']+'/orphan_cache'; N={}
for e in os.scandir(C):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in N or N[a][0]<m: N[a]=(m,e.path)
X=sys.argv[1:]; R={x:{'D':[],'U':[]} for x in X}
for a,(m,p) in N.items():
    t=open(p,errors='replace').read()
    for x in X:
        if x in t:
            for l in t.split('\n'):
                k,_,s=l.partition('\t')
                if s.startswith(x): R[x].setdefault(k,[]).append(a)
print(len(N),'rows in the cache')
for x in X: print(x,'| D',len(set(R[x]['D'])),' '.join(sorted(set(R[x]['D']))[:40]),'| U',len(set(R[x]['U'])),' '.join(sorted(set(R[x]['U']))[:20]))
