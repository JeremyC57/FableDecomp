"""pairset.py MKPAIRS OUT BHAND.. : pairs of my mkpairs.py list, targets checked against B's HAND lists"""
import sys
mk={}; B={}
for l in open(sys.argv[1]):
    q=l.rstrip('\n').replace('#data ','').split('\t')
    if len(q)>=4: mk[(q[0],q[1])]=(q[2],q[3],l.startswith('#data'))
for f in sys.argv[3:]:
    for l in open(f).read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>=4: B[(q[0],q[1])]=(q[2],q[3])
o=[]
for k,v in mk.items():
    b=B.get(k)
    if b and b[0]!=v[0]: print('NAME DIFFERS',k,b,v)
    if b: o.append(k+b)
    else: print('only mine',v[2] and 'DATA' or '',k[0],k[1][:90],'->',v[0][:110],v[1]); 
    if not b and not v[2]: o.append(k+v[:2])
for k,v in B.items():
    if k not in mk and k[1]!=v[0]: print('only B',k[0],k[1][:80],v[0][:80],v[1])
open(sys.argv[2],'w').write(''.join('\t'.join(x)+'\n' for x in o)); print(len(o),'pairs')
