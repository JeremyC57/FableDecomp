import os,collections
S='/opt/fable_lane';D=S+'/sr/SR11/'
want=collections.defaultdict(set)
for l in open(D+'PROPOSALS.tsv').read().split('\n')[1:]:
    p=l.split('\t')
    if len(p)>2: want[p[2]].add(p[0])
new={}
for e in os.scandir(S+'/orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8];m=e.stat().st_mtime
        if a not in new or m>new[a][0]: new[a]=(m,e.path)
kinds=collections.Counter();hit=[]
for a,(m,p) in new.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        k,_,s=l.rstrip('\n').partition('\t')
        if s in want:
            t=min(want[s]); kinds[k]+=1
            if k!='U' and a!=t: hit.append((t,a,k,s[:90]))
print(kinds)
for h in sorted(hit): print(*h)
