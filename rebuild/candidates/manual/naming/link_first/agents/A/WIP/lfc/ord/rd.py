import struct,sys
b=open(sys.argv[1],'rb').read(); sp,n=struct.unpack_from('<II',b,8); st=sp+18*n; i=0; L=[]
while i<n:
    q=b[sp+18*i:sp+18*i+8]; v,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8)
    nm=q.rstrip(b'\0').decode() if q[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0')[0].decode()
    if sec>0 and ty==0x20: L.append((sec,nm.split('@@')[0].replace('@CEmitLH','').lstrip('?')))
    i+=1+aux
print(sys.argv[1][2:-4].ljust(28),' '.join(x[1] for x in sorted(L)))
