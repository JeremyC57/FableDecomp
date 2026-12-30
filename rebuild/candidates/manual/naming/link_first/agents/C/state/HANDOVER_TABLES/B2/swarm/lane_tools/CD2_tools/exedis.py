# exedis.py ADDR LEN: disassembly of Fable.exe
import sys,os,struct
from capstone import *
d=open(os.environ['FABLE_EXE'],'rb').read(); a=int(sys.argv[1],16); n=int(sys.argv[2])
e=struct.unpack_from('<I',d,0x3c)[0]; k=struct.unpack_from('<H',d,e+6)[0]; o=e+24+struct.unpack_from('<H',d,e+20)[0]
for i in range(k):
    vs,va,rs,ro=struct.unpack_from('<IIII',d,o+40*i+8)
    if va<=a-0x400000<va+max(vs,rs): f=a-0x400000-va+ro
for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(d[f:f+n],a): print('  %x %s %s'%(x.address,x.mnemonic,x.op_str))
