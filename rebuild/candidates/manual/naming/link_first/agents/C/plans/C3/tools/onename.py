"""onename.py: after all changes, no name stands at two addresses. Own names of every PROVEN row are read from its NEW object. (deliberate mistake: onename.py test gives one row its neighbour's name)"""
import sys,os; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
from ownrel import *
N={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv') if r['symbol']}; ch={}
hf={r[0] for r in RD('hdrfix.tsv') if r[1]=='PROVEN'}; th={r[0] for r in RD('thin.tsv') if r[1]=='PROVEN'}
for r in RD('decide.tsv')[1:]: 
    if r[1]=='self': ch[r[2]]=r[5]
for r in RD('final.tsv'):
    if r[1]!='PROVEN' or r[0] in th: continue
    L=rel(T+('/tmp/fin2/%s.obj' if r[0] in hf else '/tmp/fin/%s.obj')%r[0],int(r[0],16)); ns={n for n,_ in L}
    if L and ch.get(r[0],N.get(r[0])) not in ns: ch[r[0]]=max(L,key=lambda z:len(z[1]))[0]
if sys.argv[1:]==['test']: ch['009ac2b0']=ch['009ab750']
A=dict(N); A.update(ch); inv={}
for a,s in A.items(): inv.setdefault(s,set()).add(a)
inv0={}
for a,s in N.items(): inv0.setdefault(s,set()).add(a)
bad=[(s,sorted(v)) for s,v in inv.items() if len(v)>1 and v&set(ch) and v!=inv0.get(s)]
print(len(ch),'own names decided or changed;',len(bad),'names at two addresses'); [print('  ',s[:120],v) for s,v in bad]
