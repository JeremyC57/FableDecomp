"""dz.py ADDR LEN: disassembly of Fable.exe; dz.py -c ADDR: all direct callers and dword references"""
import sys,struct,os
from capstone import *
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; oh=struct.unpack_from('<H',b,pe+20)[0]
SE=[struct.unpack_from('<IIII',b,pe+24+oh+40*i+8) for i in range(n)]
def off(a):
    for vs,va,rs,ro in SE:
        if va<=a-0x400000<va+rs: return a-0x400000-va+ro
if sys.argv[1]=='-c':
    for A in sys.argv[2:]:
        A=int(A,16); vs,va,rs,ro=SE[0]
        for o in range(ro,ro+rs-5):
            if b[o] in(0xe8,0xe9) and struct.unpack_from('<i',b,o+1)[0]+0x400000+va+o-ro+5==A: print('%08x %s %08x'%(A,'call' if b[o]==0xe8 else 'jmp',0x400000+va+o-ro))
        p=struct.pack('<I',A); o=b.find(p)
        while o>=0:
            for vs,va,rs,ro in SE:
                if ro<=o<ro+rs: print('%08x ref %08x'%(A,0x400000+va+o-ro))
            o=b.find(p,o+1)
else:
    A=int(sys.argv[1],16); o=off(A)
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(b[o:o+int(sys.argv[2],0)],A): print('%08x %-22s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str))
