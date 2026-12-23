# binders.py ADDR.. : every landed row whose newest census file names a symbol at ADDR (address -> symbol -> rows)
import glob,os,sys,subprocess,collections
C='LANEROOT/census/cache/'; A=set(sys.argv[1:]); new={}
for e in os.scandir(C):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in new or m>new[a][0]: new[a]=(m,e.path)
R=collections.defaultdict(lambda: collections.defaultdict(list))
for a,(m,p) in new.items():
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>=2 and q[1] in A and l[0]!='#': R[q[1]][q[0]].append(a)
for t in sys.argv[1:]:
    print('==',t)
    for s,r in R[t].items(): print('  ',s[:200],' '.join(sorted(r)))
