"""dis.py FROM LEN .. : Fable.exe"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import rd; import capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a,n in zip(A[::2],A[1::2]):
    print('==',a)
    for i in md.disasm(rd(int(a,16),int(n)),int(a,16)): print('%08x %-7s %s'%(i.address,i.mnemonic,i.op_str))
