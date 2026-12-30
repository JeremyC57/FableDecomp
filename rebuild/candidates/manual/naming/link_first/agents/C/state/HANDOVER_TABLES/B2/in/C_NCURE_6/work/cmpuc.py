import sys
N='SCRATCH/lanes/CB3/nc6/'
def rd(f):
    d={}
    for l in open(N+f):
        q=l.rstrip('\n').split('\t')
        if len(q)>5 and q[0]!='EQUAL':d[q[0],q[6]]=(q[1],q[2],q[4],q[5])
    return d
h,n=rd('uc_h.out'),rd(sys.argv[1] if len(sys.argv)>1 else 'uc_n.out')
print('HEAD diff',len(h),'used',sum(v[2].startswith('USED') for v in h.values()),'| kit diff',len(n),'used',sum(v[2].startswith('USED') for v in n.values()))
for k,v in sorted(n.items()):
    if k not in h:print('NEW',k[0],v[0],v[1],v[2][:60],v[3][:60],k[1][:120])
    elif v!=h[k]:print('CHANGED',k[0],v[0],v[1],'was',h[k][1],v[2][:6],k[1][:100])
