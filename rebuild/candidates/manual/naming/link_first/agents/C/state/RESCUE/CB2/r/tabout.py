# tabout.py KIT : rows outside the kit whose newest cached object defines (D) or uses (U) a class table of the kit's tables.tsv
import os,sys,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; N=S+'lanes/CB2/r/%s/'%sys.argv[1]
T={}
for l in open(N+'tables.tsv'):
    q=l.rstrip('\n').split('\t'); T[q[6]]=q[5]; T[q[6].replace('@NCreatureMode','')]=q[5]
R=set(open(N+'in.txt').read().split()); best={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in best or m>best[a][0]: best[a]=(m,e.path)
n=collections.Counter()
for a,(m,p) in sorted(best.items()):
    for l in open(p,errors='replace'):
        x=l[2:].rstrip('\n').split('\t')[0]
        if x in T:
            n[l[0],a in R]+=1
            if a not in R: print(l[0],a,T[x],x)
print(len(best),dict(n))
