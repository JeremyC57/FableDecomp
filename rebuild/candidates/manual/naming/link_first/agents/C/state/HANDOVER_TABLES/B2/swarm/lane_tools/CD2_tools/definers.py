# definers.py names.tsv(symbol kit row) OUT: every landed row whose symbol cache entry (shared orphan_cache, newest entry of the row) defines one of the names
import os,sys,re,collections
S=os.environ['S'];C=S+'/orphan_cache'; N={}
for l in open(sys.argv[1]): q=l.rstrip('\n').split('\t'); N[q[0]]=q[1:]
new={}
for e in os.scandir(C):
    a=e.name[:8]; m=e.stat().st_mtime
    if e.name.endswith('.tsv') and (a not in new or m>new[a][0]): new[a]=(m,e.path)
D=collections.defaultdict(list)
for a,(m,p) in new.items():
    for l in open(p,errors='replace'):
        if l[:2]=='D\t':
            x=l[2:].rstrip('\n')
            if x in N: D[x].append(a)
with open(sys.argv[2],'w') as f:
    for x in sorted(N): f.write('\t'.join([N[x][0],N[x][1],x,' '.join(sorted(D[x]))])+'\n')
print(len(new),'rows read')
