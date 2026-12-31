"""odis.py OBJ SYMBOLPART : disassembly of the functions of an object with their relocation names"""
import sys,os,struct
from capstone import *
b=open(sys.argv[1],'rb').read(); n,ps,ny=struct.unpack_from('<H4xII',b,2); st=ps+18*ny; sy={};i=0
while i<ny:
    o=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8); q=st+struct.unpack_from('<I',b,o+4)[0]
    sy[i]=((b[q:b.index(b'\0',q)] if b[o:o+4]==b'\0\0\0\0' else b[o:o+8].rstrip(b'\0')).decode('latin1'),v,s,t); i+=1+a
md=Cs(CS_ARCH_X86,CS_MODE_32); h0=20+struct.unpack_from('<H',b,16)[0]
for nm,v,s,t in sy.values():
    if s>0 and t&0x20 and sys.argv[2] in nm:
        o=h0+40*(s-1); rs,rp,rr=struct.unpack_from('<III',b,o+16); nr=struct.unpack_from('<H',b,o+32)[0]; R={struct.unpack_from('<I',b,rr+10*j)[0]:sy[struct.unpack_from('<I',b,rr+10*j+4)[0]][0] for j in range(nr)}
        print('==',nm)
        for x in md.disasm(b[rp+v:rp+rs],0):
            k=[R[z+v] for z in range(x.address,x.address+x.size) if z+v in R]; print(x.mnemonic,x.op_str,' '.join(k)[:70])
