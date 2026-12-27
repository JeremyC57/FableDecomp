import sys,struct
from capstone import *
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
va,rs,ro=struct.unpack_from('<III',d,pe+24+o+12); g=lambda a,n:d[ro+a-0x400000-va:ro+a-0x400000-va+n]
m=Cs(CS_ARCH_X86,CS_MODE_32)
def f(a):
    r=[]
    for i in m.disasm(g(a,200),a):
        x=i.op_str
        if i.mnemonic[0]=='j' and x.startswith('0x') and a<=int(x,16)<a+200: x='+%x'%(int(x,16)-a)
        r.append((i.mnemonic,x))
        if i.mnemonic in('ret','jmp') and not (i.mnemonic=='jmp' and x.startswith('+')): break
    return r
A,B=f(0x6e7b80),f(0x7e74d0); print(len(A),len(B),'SAME' if A==B else 'DIFFERENT')
for x,y in zip(A,B): print(x,y if x!=y else '')
