import sys,os; sys.path.insert(0,'.'); sys.path.insert(0,os.environ['S']+'/keep/ED6'); a,s=sys.argv[1:3]; sys.argv=['x']
from fcmp import f
from chk import *
import capstone
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for k,v in f(a).items():
    if s in k: print(k[:90],v[:2]); print('; '.join('%s %s'%(i.mnemonic,i.op_str) for i in C.disasm(v[2],0))[:900])
