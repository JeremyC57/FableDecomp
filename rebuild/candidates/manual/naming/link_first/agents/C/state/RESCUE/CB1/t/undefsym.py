"""undefsym.py OBJ...: external symbols that each object needs"""
import struct,sys
for p in sys.argv[1:]:
    d=open(p,'rb').read(); so,n=struct.unpack_from('<II',d,8); st=so+18*n; i=0
    while i<n:
        e=so+18*i; nm=d[e:e+8]; s=(d[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0')[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0')).decode(); v,sec,ty,sc,ax=struct.unpack_from('<IhHBB',d,e+8)
        if sec==0 and sc==2: print(p.split('/')[-1][:8],s)
        i+=1+ax
