"""dis.py ADDR [LEN]: retail disassembly (to the screen only)"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
import capstone
def dis(a,n):
    X=Exe(); b=X.b[a-0x400000:a-0x400000+n]
    for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(b,a): print('%08x %s %s'%(i.address,i.mnemonic,i.op_str))
if __name__=='__main__':
    for z in sys.argv[1:]:
        a,_,n=z.partition(':'); print('---',a); dis(int(a,16),int(n or 40))
