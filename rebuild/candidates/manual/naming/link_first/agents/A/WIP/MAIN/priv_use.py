import collections,os,re,sys
L='rebuild/candidates/manual/naming/link_first/'
P={l.split('\t')[0]:int(l.split('\t')[1]) for l in open(L+'PRIVATE_COPIES.tsv').read().splitlines()[1:]}
W=[l.split('\t') for l in open(L+'agents/B/state/STRONG/research/sheets/WRONG_BODY/WRONG_BODY.tsv').read().splitlines()[1:]]
C=os.environ['S']+'/census/cache/'; tab=collections.defaultdict(set); have=set()
import concurrent.futures as cf
def rd(f):
    out=[]
    for l in open(C+f,errors='replace').read().splitlines()[1:]:
        q=l.split('\t'); out.append((q[0],q[1] if len(q)>1 else ''))
    return f[:8],out
U=collections.defaultdict(set); n=0
for f in os.listdir(C):
    a,o=rd(f); have.add(a); n+=len(o)
    for s,t in o: U[s].add((a,t))
print('entries',len(have),'references read',n)
hit=sorted(set(P)&set(U)); print('private names used by a graded function',len(hit))
for h in hit: print('  ',P[h],sorted(U[h])[:4],h[:120])
ok=[0,0]
for q in W:
    if q[4] in have: ok[q[6] in U and any(a==q[4] for a,_ in U[q[6]])]+=1
print('control: uses of B\'s sheet found again (missing, found)',ok)
