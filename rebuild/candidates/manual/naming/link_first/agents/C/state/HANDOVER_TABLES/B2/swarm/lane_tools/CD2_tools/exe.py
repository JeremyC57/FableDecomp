"""exe.py ADDR LEN [ADDR LEN..]: listing of Fable.exe on screen only"""
import sys,os; sys.path.insert(0,os.environ['L']+'/x5'); import fn
from capstone import *
m=Cs(CS_ARCH_X86,CS_MODE_32); a=sys.argv[1:]
for i in range(0,len(a),2):
    v=int(a[i],16); print('---',a[i])
    for x in m.disasm(bytes(fn.rd(v,int(a[i+1],0))),v): print('%x %s %s'%(x.address,x.mnemonic,x.op_str))
