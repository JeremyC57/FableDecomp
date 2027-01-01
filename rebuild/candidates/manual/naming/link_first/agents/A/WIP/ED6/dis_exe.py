"""dis_exe.py ADDR:LEN .. : disassembly of Fable.exe"""
import os,sys,struct
from capstone import *
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns,=struct.unpack_from('<H',b,pe+6); oh,=struct.unpack_from('<H',b,pe+20)
def rd(va,n):
    r=va-0x400000
    for i in range(ns):
        vs,v,rs,ra=struct.unpack_from('<IIII',b,pe+24+oh+40*i+8)
        if v<=r<v+max(vs,rs): return b[ra+r-v:ra+r-v+n]
for q in sys.argv[1:]:
    a,n=q.split(':'); a=int(a,16); print(hex(a))
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(rd(a,int(n)),a): print('  %x %s %s'%(i.address,i.mnemonic,i.op_str))
