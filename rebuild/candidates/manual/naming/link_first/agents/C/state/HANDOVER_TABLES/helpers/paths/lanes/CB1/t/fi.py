import re
from lib import *
import struct
D=L+'/v10/fi/'
Y={'0099eb40':'?MakeOwnCopyOfDataOrEmptyString@CCharString@@IAEXXZ','009a07a0':'??0CCharStringData@@QAE@JD@Z','009a0550':'??0?$CBasicString@D@@QAE@KD@Z'}
def go(a,f):
    o=D+a+'.obj'
    if os.path.exists(o): os.unlink(o)
    r=cc(os.path.relpath(D+a+'.cpp',W),o,flags(a)+' '+f)
    if not os.path.exists(o): return 'CC '+str(r)[-200:]
    d=open(o,'rb').read(); sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; S={}
    while i<n:
        q=d[sp+18*i:sp+18*i+18]; nm=(d[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0] if q[:4]==b'\0'*4 else q[:8].rstrip(b'\0')).decode('latin1'); v,sec,t,c,x=struct.unpack_from('<IhHBB',q,8); S[i]=(nm,v,sec); i+=1+x
    for nm,v,sec in S.values():
        if nm==Y[a] and sec>0:
            q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(sec-1)); b=bytearray(d[q[4]:q[4]+q[3]]); e=bytearray(rd(int(a,16),q[3])); C=[]
            for j in range(q[7]):
                k,si,_=struct.unpack_from('<IIH',d,q[5]+10*j); b[k:k+4]=e[k:k+4]=b'\0'*4; C.append(S[si][0].split('@@')[0])
            return '%d %s %s'%(len(b),'EQUAL' if b==e else 'DIFF',C)
for a in Y:
    for f in ['']+['/d2inlT%d'%n for n in (20,30,40,50,60,70,80,100,150,300)]+['/d2inlS%d'%n for n in (5,10,15,20,30,40,60,100)]:
        print(a,f or 'plain',go(a,f)); 
        if not f and a!='0099eb40': break
