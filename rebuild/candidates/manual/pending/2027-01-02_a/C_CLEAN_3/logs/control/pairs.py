"""pairs.py : the callee pairs of the kit's rows, read from the objects of the head (o/h_<row>.obj, home_report.py) and the new ones (o/<unit>.obj): same bytes, so the relocation at the same place names the same
address; each place whose name changes gives one line `row old new address` (address from Fable.exe). -> pairs.tsv, which mkinput.py takes into HAND.tsv"""
import os,sys,struct; sys.argv=['x']*3; K=os.environ['K'].rstrip('/')+'/'; sys.path[:0]=[K,os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs; from src import LEAF,PAR; e=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',e,60)[0]; o=pe+24+struct.unpack_from('<H',e,pe+20)[0]; va,rs,ro=struct.unpack_from('<III',e,o+12)
S={l.split('\t')[0]:l.split('\t')[1] for l in open(os.environ['W'].rstrip('/')+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}; R=[]
for a in LEAF:
    H=funcs(K+'o/h_%s.obj'%a); F=funcs(K+'o/%s.obj'%PAR.get(a,a)); n=LEAF[a]; h=n if n in H else S.get(a)
    if h not in H: print(a,'own name not found in the object of the head'); continue
    x={r[0]:r[2] for r in H[h][2]}; y={r[0]:r[2] for r in F[n][2]}
    if set(x)!=set(y) or len(H[h][1])!=len(F[n][1]): print(a,'places differ',sorted(set(x)^set(y))); continue
    for p in sorted(x):
        if x[p]!=y[p]:
            b=int(a,16)+p; t=b+4+struct.unpack_from('<i',e,ro+b-0x400000-va)[0]; q=(a,x[p],y[p],'%08x'%(t&0xffffffff))
            if q not in R and q[3]!=a: R.append(q)
open(K+'pairs.tsv','w').write(''.join('\t'.join(r)+'\n' for r in R)); [print(*r) for r in R]
