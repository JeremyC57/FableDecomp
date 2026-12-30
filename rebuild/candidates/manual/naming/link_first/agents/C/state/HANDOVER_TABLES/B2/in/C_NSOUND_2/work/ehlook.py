"""ehlook.py ROW..: the first calls and the first writes of the exception state of a row in Fable.exe"""
import sys; sys.path.insert(0,'SCRATCH/lanes/CD2/x5'); import fn,capstone,re
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a in sys.argv[1:]:
    print('==',a); n=0; esp=None
    for i in m.disasm(bytes(fn.rd(int(a,16),400)),int(a,16)):
        print('  %s %s'%(i.mnemonic,i.op_str),end=' ;'); n+=1
        if n>34 or i.mnemonic=='ret': break
        if i.mnemonic=='call' and n>10: break
    print()
