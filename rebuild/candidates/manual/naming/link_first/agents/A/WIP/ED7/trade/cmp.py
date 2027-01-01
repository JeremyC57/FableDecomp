import sys; P=sys.argv[1]; sys.argv=['copies7.py','x','x']; 
import copies7 as K; from lib7 import *
F=funcs(P); R='0059b79a 0059d9ad 005a04f7 005a30a1 005a4cdd 005a5b31 005a6769 005a94bd 005ac10e 005aceda 005ae972'.split()+[x.split(':')[0] for x in os.environ.get('EXTRA','').split() if x.split(':')[0] not in '0059b79a 005aceda']; R=sorted(set(R)); BY={a:n for n in F for a in K.B.get(n,()) if a in R}; BY.update({x.split(':')[0]:n for x in os.environ.get('EXTRA','').split() for n in F if x.split(':')[0] not in BY and ('?%s@CTCInventoryTrade@@'%x.split(':')[1].replace('\\b','')) in n})
L={'0059b79a':897,'0059d9ad':21,'005a04f7':9469,'005a30a1':917,'005a6769':1336}
reach=[]
for a in R:
    n=BY.get(a)
    if not n: print(a,'not written'); continue
    reach.append(n); w=K.eq(F[n][1],F[n][2],int(a,16)); b=F[n][1]; x=rd(int(a,16),len(b)); m=set()
    for o,t,_ in F[n][2]: m|=set(range(o,o+4))
    d=[i for i in range(len(b)) if b[i]!=x[i] and i not in m]
    print(a,'EQ' if not w else 'NEQ %s'%w,len(b),'first difference at',hex(d[0]) if d else '-',len(d),n[:50])
i=0
while i<len(reach):
    for o,t,m in F[reach[i]][2]:
        if m in F and m not in reach: reach.append(m)
    i+=1
for n in reach:
    A=K.B.get(n,set())
    if A & set(R): continue
    s,b,rel=F[n]
    if not A: print('  no address',len(b),n[:120]); continue
    v=min((K.eq(b,rel,int(q,16)),q) for q in A)
    if v[0] or s!=2: print('  copy',v[1],'STRONG' if s!=2 else '',v[0] or 'EQ',len(b),n[:110])
