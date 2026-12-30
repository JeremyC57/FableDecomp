import sys; sys.path.insert(0,'.')
import copyhome as C; from grade import *; from copyhome import *
S1=sys.argv[1]
H=head(['00749810']) ; N=new(S1,['00749810','0044f71b'])
R={}
import csv
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.split('\t'); 
    if len(q)>1: R.setdefault(q[1],q[0])
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.split('\t')
    if len(q)>1: R.setdefault(q[0],q[1])
R['??_GCTCNoiseDef@@UAEPAXI@Z']='0044f71b'
for t,o in (('HEAD',H['00749810']),('NEW',N['00749810'])):
    print(t,o.get('err') or '')
    for n,(x,rel) in sorted(C.fns(o).items()):
        a=R.get(n); f=func(o,n)
        print('  ',len(f[0]),a or '-',('EQ' if retail(a,f)[0] else 'DIFF') if a else 'no home',n[:70])
