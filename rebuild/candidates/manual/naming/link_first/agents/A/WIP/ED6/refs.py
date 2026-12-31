"""refs.py OBJ PATTERN : which functions of the object have a relocation to a symbol with PATTERN"""
import sys,struct
b=open(sys.argv[1],'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; nm={}; sec={}; i=0
while i<ns:
    o=ps+18*i; x=b[o:o+8]; x=x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]
    v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8); nm[i]=x.decode('latin1')
    if s>0 and ty==0x20 and c in(2,3): sec.setdefault(s,[]).append(x.decode('latin1'))
    i+=1+a
for i in range(n):
    o=20+oh+40*i; size,raw,rel,ln,nr=struct.unpack_from('<IIIIH',b,o+16)
    for k in range(nr):
        va,si,ty=struct.unpack_from('<IIH',b,rel+10*k)
        if sys.argv[2] in nm.get(si,''): print('ref from',sec.get(i+1,['section %d'%(i+1)])[0][:90],'at',hex(va),'size',size)
for s,l in sec.items():
    for x in l:
        if sys.argv[2] in x: print('defined',x[:90],'size',struct.unpack_from('<I',b,20+oh+40*(s-1)+16)[0])
