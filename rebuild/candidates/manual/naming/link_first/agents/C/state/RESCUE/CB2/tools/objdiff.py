"""objdiff.py OBJ1 OBJ2 SYMBOLPREFIX: byte and relocation differences of one function in two objects"""
import struct,sys
def F(p,pre):
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; N={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); N[i]=(q.decode('latin-1'),struct.unpack_from('<h',b,o+12)[0],b[o+16]); i+=1+b[o+17]
    for q,s,c in N.values():
        if q.startswith(pre) and s>0:
            h=20+40*(s-1); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
            return b[ptr:ptr+sz],{struct.unpack_from('<I',b,rp+10*j)[0]:N[struct.unpack_from('<I',b,rp+10*j+4)[0]][0] for j in range(nr)}
x,r=F(sys.argv[1],sys.argv[3]); y,s=F(sys.argv[2],sys.argv[3])
d=[i for i in range(min(len(x),len(y))) if x[i]!=y[i]]; print('sizes',len(x),len(y),'bytes differing',len(d),[hex(i) for i in d[:20]])
k=[i for i in sorted(set(r)|set(s)) if r.get(i)!=s.get(i)]; print('relocs',len(r),len(s),'differing',len(k)); [print(' ',hex(i),str(r.get(i))[:90],'|',str(s.get(i))[:90]) for i in k[:24]]
