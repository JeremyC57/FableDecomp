# unres.py OBJ : outside symbols, and the functions the object holds
import struct,sys
b=open(sys.argv[1],'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; U=[]; H=[]
while i<ny:
    o=sp+18*i; n=b[o:o+8]; n=(b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0',1)[0] if n[:4]==b'\0'*4 else n.rstrip(b'\0')).decode('latin-1'); s,=struct.unpack_from('<h',b,o+12); v,=struct.unpack_from('<I',b,o+8); c=b[o+16]
    if s==0 and c==2 and v==0: U.append(n)
    elif s>0 and c==2 and n[0]=='?' and not n.startswith('??_C'): H.append(n)
    i+=1+b[o+17]
print(len(U),'outside:'); [print('  ',x) for x in U]; print(len(H),'held:',' '.join(H))
