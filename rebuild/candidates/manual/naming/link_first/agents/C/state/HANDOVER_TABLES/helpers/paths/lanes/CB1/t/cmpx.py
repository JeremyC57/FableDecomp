# cmpx.py ROW...: in tree $W compile each row, compare its own function (Leaf line) with Fable.exe: relocated fields masked, length of the object's section
from lib import *
import struct,re
def sec(o,part):
    d=open(o,'rb').read(); sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; N={}; J=0
    while J<n:
        r=d[sp+18*J:sp+18*J+18]; N[J]=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); J+=1+r[17]
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; v,s,ty,c,x=struct.unpack_from('<IhHBB',r,8)
        if N[i]==part and s>0:
            q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(s-1)); b=bytearray(d[q[4]+v:q[4]+q[3]]); R=[(struct.unpack_from('<I',d,q[5]+10*j)[0]-v,N[struct.unpack_from('<I',d,q[5]+10*j+4)[0]]) for j in range(q[7])]; return b,R
        i+=1+x
def cmpr(a,o,leaf):
    x=sec(o,leaf)
    if not x: return 'no '+leaf
    b,R=x; e=bytearray(rd(int(a,16),len(b)))
    for k,_ in R: b[k:k+4]=e[k:k+4]=b'\0'*4
    return ('EQUAL' if b==e else 'DIFF at %x'%next(i for i in range(len(b)) if b[i]!=e[i])),len(b)
if __name__=='__main__':
    os.makedirs(L+'/v12/cx',exist_ok=True)
    for a in sys.argv[1:]:
        o=L+'/v12/cx/%s.obj'%a; t=open(W+'/'+src(a),encoding='latin1').read(); leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1]; r=cc(src(a),o,flags(a)); print(a,flags(a) or '-',r[0],r[1][-300:] if r[0] else '',cmpr(a,o,leaf) if not r[0] else '')
