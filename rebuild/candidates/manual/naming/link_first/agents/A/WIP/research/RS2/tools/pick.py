import diag as G,random,sys
from diag import *
random.seed(int(sys.argv[1])); L=[]
for t,x in T.items():
    c=tcls(t)
    for o in x['emit']:
        if x['verdict'][o][0]=='right': continue
        D=st[o]; k=c if c and c in D else None
        if k and D[k]['file']=='<stdin>':
            ch=chain(D,k)
            if all(q in D and D[q]['file']=='<stdin>' for q in ch): L.append((o,t,ch))
print(len(L),len({l[0] for l in L}))
import ct
for o,t,ch in random.sample(L,int(sys.argv[2])):
    print('=====',o,t,ch); s=open(ct.path(o),errors='replace').read(); print('\n'.join(l[:170] for l in s.splitlines() if not l.startswith('//'))[:1500])
