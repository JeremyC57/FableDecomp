# emitcomp.py CANDLIST OUT: compile each row of CANDLIST in tree $W and list the constructors it defines STRONG (no COMDAT, or COMDAT selection 1) that another landed row has as its own name
from lib import *
from neqx import read
import struct
SS={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if q[1].startswith('??0'): SS.setdefault(q[1],[]).append(q[0])
def sel(o):
    d=open(o,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,n=struct.unpack_from('<II',d,8); i=0; R={}
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; v,s,ty,c,x=struct.unpack_from('<IhHBB',r,8)
        if c==3 and x and v==0 and s>0 and s not in R: R[s]=d[sp+18*(i+1)+14]
        i+=1+x
    return R
os.makedirs(L+'/v12/em',exist_ok=True); out=open(sys.argv[2],'w')
for a in sorted({l.split('\t')[0] for l in open(sys.argv[1])}):
    o=L+'/v12/em/%s.obj'%a; r=cc(src(a),o,flags(a))
    if r[0]: print(a,'NOCOMPILE',file=out,flush=True); continue
    S,Y=read(o); R=sel(o)
    for y in Y:
        if y[2]>0 and y[3]==2 and y[0] in SS and a not in SS[y[0]] and R.get(y[2],0) in (0,1): print(a,y[0],','.join(SS[y[0]]),sep='\t',file=out,flush=True)
    os.unlink(o)
print('END',file=out,flush=True)
