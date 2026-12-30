import sys
sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control');import fill_bytes as F
from capstone import *
a=sys.argv[1];R=F.retail('SCRATCH/dl/game/Fable The Lost Chapters/Fable.exe',a,int(sys.argv[2]))
for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(R,int(a,16)):print('%x %s %s'%(i.address,i.mnemonic,i.op_str))
