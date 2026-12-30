import sys;A=sys.argv[1:];sys.argv=['x']
from ext import *
for a in A:
    r,s=a.split(':');o='obj/n/%s.obj'%r;d,R=fn.fn(o,own_name(o,r));cs=Cs(CS_ARCH_X86,CS_MODE_32);print('==',a);n=int(s,16)
    for z in cs.disasm(bytes(d),0):
        if '[ebp - %s]'%(hex(n) if n>9 else n) in z.op_str or '[ebp - %d]'%n in z.op_str:print('  %x %s %s'%(z.address,z.mnemonic,z.op_str))
