"""dis.py ROW [SYMBOLPART]: the row's own function (or a copy) with the names of its places"""
import sys
from ext import *
r=sys.argv[1];o=N+'obj/n/%s.obj'%r;n=own_name(o,r) if len(sys.argv)<3 else next(y[0] for y in syms(o) if y[2]>0 and sys.argv[2] in y[0])
d,R=fn.fn(o,n);cs=Cs(CS_ARCH_X86,CS_MODE_32);m={a:b for a,b,c in R};print(n[:150])
for z in cs.disasm(bytes(d),0):
    k=[m[q] for q in range(z.address,z.address+z.size) if q in m];print('%x'%z.address,z.mnemonic,z.op_str,k[0][:90] if k else '')
