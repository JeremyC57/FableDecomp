"""orph1.py NAMEPART.. : landed rows whose newest entry in the shared orphan cache defines (D) or uses (U) a symbol that holds a text; the symbols are listed with counts"""
import os,sys,re,collections
S=os.environ['S']; N={}
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in N or N[a][0]<m: N[a]=(m,e.path)
R=collections.defaultdict(list)
for a,(m,p) in N.items():
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and any(x in re.sub('0x[0-9a-f]{8}','0xH',q[1]) for x in sys.argv[1:]): R[re.sub('0x[0-9a-f]{8}','0xH',q[1]),q[0]].append(a)
print(len(N),'rows');[print(k[1],len(v),k[0],sorted(v)[:14]) for k,v in sorted(R.items())]
