import os
W=os.environ['S']+'/wt_coord/rebuild/oracles/'; D=os.environ['L']+'/v12/sh/'
N=dict(l.rstrip('\n').split('\t') for l in open(D+'names.tsv')); SS={}
for l in open(W+'self_symbols.tsv'): q=l.rstrip('\n').split('\t'); SS.setdefault(q[0],q[1])
R={}
for l in open(W+'reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1] in N: R.setdefault(q[1],[]).append((q[0],q[2]))
for a,n in N.items():
    s=SS.get(a,'-'); print(a,'HOME-OK' if s==n else 'HOME '+s, '' if s==n else '-> '+n)
    for b,r in R.get(a,()):
        if b!=n and not(n.startswith('??_G') and b==n.replace('??_G','??_E')): print('     ',r,b)
