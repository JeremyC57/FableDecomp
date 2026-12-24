# rel.py OBJ SYM: relocations of the section that defines SYM
import sys,struct
d=open(sys.argv[1],'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; S={}
while i<n:
    r=d[sp+18*i:sp+18*i+18]; nm=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',r,8); S[i]=(nm,v,s); i+=1+a
for k,(nm,v,s) in S.items():
    if nm==sys.argv[2] and s>0:
        q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(s-1))
        for j in range(q[7]):
            o,y,t=struct.unpack_from('<IIH',d,q[5]+10*j); print('+%x'%o,t,S[y][0])
