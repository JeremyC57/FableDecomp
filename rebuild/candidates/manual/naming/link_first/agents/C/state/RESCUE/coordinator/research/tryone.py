# tryone.py ADDR FILE [HEADERDIR]: compiles FILE for the row ADDR, compares its own function (Leaf) with Fable.exe: bytes and every bound reference
import sys,os,re
if len(sys.argv)>3: os.environ['FABLE_HDR_OVERLAY']=sys.argv[3]
from lib import *
from neqx import read
import cmpx
a,f=sys.argv[1:3]; o=os.environ['S']+'/research/zz_try.obj'
r=cc(os.path.relpath(f,W),o,flags(a))
if r[0]: print('COMPILE',str(r[1])[-900:]); sys.exit(1)
lf=re.search(r'^//\s*Leaf:\s*(\S+)',open(f,encoding='latin1').read(),re.M)[1]; t,u=bind(); SX,Y=read(o)
y=[y for y in Y if y[0]==lf and y[2]>0]
if not y: print('NO LEAF',lf); sys.exit(1)
x=cmpx.cmpr(a,o,lf); print(a,x)
for k,sn,ty in SX[y[0][2]][2]:
    k-=y[0][1]; v=dw(int(a,16)+k); v=(v+int(a,16)+k+4)&0xffffffff if ty==20 else v; print('   %08x'%v,sn[:110],'' if sn not in t else 'ok' if '%08x'%v in t[sn] else 'bound to %s'%sorted(t[sn])[:3])
