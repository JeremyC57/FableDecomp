from lib import *
import struct,sys
t,u=bind()
from neqx import read
a='00c449a0'; r=cc(src(a),L+'/v12/x.obj','/O2 /Oy /W3'); print(r[0],str(r[1:])[:1500])
if not r[0]:
    S,Y=read(L+'/v12/x.obj')
    for y in Y:
        if y[2]>0 and y[3]==2: print(y, S[y[2]][0])
    for y in Y:
        if y[0].startswith('??_7') and y[2]>0: print(y[0],[q[1] for q in S[y[2]][2]])
    import cmpx; print(cmpx.cmpr(a,L+'/v12/x.obj','??_GCCoda2DSource@@UAEPAXI@Z'))
    os.system('mkdir -p %s/v12/c4; cp %s/v12/x.obj %s/v12/c4/00c449a0.obj; python3 %s/t/neqx.py %s/v12/c4 00c449a0'%((L,)*5))
