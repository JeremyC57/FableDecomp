"""ld.py: ld_src.txt / ld_head.txt (swarm/localdefs.py on src and head) by kind of shared header, only rows of the kit, and which stand in HEAD's text of the same row"""
import collections
R=set(open('rows.txt').read().split())
def rd(f):
    d=collections.defaultdict(set)
    for l in open(f):
        q=l.split('\t')
        if len(q)==5 and q[0] in R and q[3]!='no header:': d[q[0],q[1]].add(q[3])
    return d
def kind(h):
    if any(x.startswith(('stlport/','stl/')) for x in h): return 'stl'
    if any(x.startswith('engine/') and not x.startswith('engine/_quarantine') for x in h): return 'engine'
    return 'other'
S,H=rd('ld_src.txt'),rd('ld_head.txt')
for n,d in(('kit',S),('HEAD',H)):
    for k in('stl','engine','other'):
        z=[x for x in d if kind(d[x])==k]; print(n,k,len(z),'classes in',len({r for r,_ in z}),'rows')
z=sorted(x for x in S if kind(S[x])=='stl'); new=[x for x in z if x not in H]; print('stl in the kit, not in HEAD\'s text of the row:',new)
print('rows',*sorted({r for r,_ in z})); print(collections.Counter(n for _,n in z)); print('other',sorted((x,sorted(S[x])[:2]) for x in S if kind(S[x])=='other'))
