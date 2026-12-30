"""align.py OBJ.. : alignment of each .text section with the names it defines"""
import sys,struct
for p in sys.argv[1:]:
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; o=[]
    while i<ny:
        x=sp+18*i; q=b[x:x+8]; n=(b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0'*4 else q.rstrip(b'\0')).decode('latin1'); k=struct.unpack_from('<h',b,x+12)[0]
        if k>0 and n[:1] in'?_' and b[20+40*(k-1):25+40*(k-1)]==b'.text': o.append((n[:60],1<<(((struct.unpack_from('<I',b,20+40*(k-1)+36)[0]>>20)&15)-1)))
        i+=1+b[x+17]
    print(p[-22:],o)
