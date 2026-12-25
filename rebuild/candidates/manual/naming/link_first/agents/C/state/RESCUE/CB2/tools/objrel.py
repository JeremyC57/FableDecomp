"""objrel.py OBJ1 OBJ2 SYMBOL : relocations and bytes of one function side by side, only the differing ones"""
import sys,struct
def rd(p,want):
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; N={}; i=0
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); v,s=struct.unpack_from('<Ih',b,o+8); N[i]=(q.decode('latin-1'),v,s); i+=1+b[o+17]
    for q,v,s in N.values():
        if q==want and s>0:
            h=20+40*(s-1); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
            return b[ptr:ptr+sz],[(struct.unpack_from('<I',b,rp+10*k)[0],N[struct.unpack_from('<I',b,rp+10*k+4)[0]],struct.unpack_from('<H',b,rp+10*k+8)[0]) for k in range(nr)]
a,b=rd(sys.argv[1],sys.argv[3]),rd(sys.argv[2],sys.argv[3])
print('bytes', 'same' if a[0]==b[0] else [i for i in range(len(a[0])) if a[0][i:i+1]!=b[0][i:i+1]][:20])
for x,y in zip(a[1],b[1]):
    if x!=y: print(x,y)
