# odis.py OBJ SYMBOL: disassembly of one function of a compiled object, relocation names beside each instruction
import struct,sys
from capstone import *
d=open(sys.argv[1],'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; p,c=struct.unpack_from('<II',d,8); st=d[p+18*c:]; S=[];i=0;N={}
while i<c:
    e=d[p+18*i:p+18*i+18]; n=(st[struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0] if e[:4]==b'\0'*4 else e[:8].rstrip(b'\0')).decode('latin1'); v,s,t,cl,ax=struct.unpack_from('<IhHBB',e,8); N[i]=(n,v,s); i+=1+ax
for k,(n,v,s) in N.items():
    if n==sys.argv[2] and s>0:
        h=20+40*(s-1); sz,ro,rr,_,nr=struct.unpack_from('<IIIIH',d,h+16); R={}
        for j in range(nr):
            a,y,t=struct.unpack_from('<IIH',d,rr+10*j); R[a]=N[y][0]
        for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(d[ro+v:ro+sz],v): print('%4x %-8s %s   %s'%(x.address,x.mnemonic,x.op_str,' '.join(R[a] for a in R if x.address<=a<x.address+x.size)))
