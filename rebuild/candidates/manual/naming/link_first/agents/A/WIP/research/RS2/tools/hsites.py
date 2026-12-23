from diag import *
import virt,need,pickle
v=virt.V()
g=collections.defaultdict(lambda:[set(),set(),None]); miss=set()
def full(q,D): return q.replace('`anon`::','')
for t,x in T.items():
    c=tcls(t)
    for o in x['emit']:
        if x['verdict'][o][0]=='right' or not c: continue
        D=st[o]
        if c not in D: continue
        for q in chain(D,c):
            if q not in D or D[q]['file']=='<stdin>': continue
            r=need.state(D[q]['body'],full(q,D),v)
            if r is None: miss.add(q); continue
            if r[0] or r[1]:
                k=(D[q]['file'].replace(W,''),D[q]['line'],full(q,D)); g[k][0].add(t); g[k][1].add(o); g[k][2]=r
print(len(g),'header definitions; without PDB record',sorted(miss))
for k,z in sorted(g.items(),key=lambda z:-len(z[1][0])): print(len(z[0]),len(z[1]),k,'missing',len(z[2][0]),z[2][0][:4],'extra',z[2][1][:6])
pickle.dump({k:(sorted(z[0]),sorted(z[1])) for k,z in g.items()},open(R+'hsites.pkl','wb'))
