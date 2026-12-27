"""fsz.py OBJ.. -- NAME.. : size of the section of each named function in each object"""
import sys,struct
i=sys.argv.index('--')
for p in sys.argv[1:i]:
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; k=0
    while k<ny:
        o=sp+18*k; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); s=struct.unpack_from('<h',b,o+12)[0]
        if q.decode('latin-1') in sys.argv[i+1:] and s>0: print(p[-20:],q.decode('latin-1'),struct.unpack_from('<I',b,20+40*(s-1)+16)[0])
        k+=1+b[o+17]
