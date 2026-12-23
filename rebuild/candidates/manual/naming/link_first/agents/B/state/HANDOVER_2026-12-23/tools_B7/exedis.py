# dis.py ADDR LEN : disassembly of Fable.exe
import sys
from capstone import *
import struct
d=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,l):
    for vs,va,rs,rp in S:
        if va<=a-0x400000<va+max(vs,rs): return d[rp+a-0x400000-va:][:l]
a=int(sys.argv[1],16); l=int(sys.argv[2],0)
for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(rd(a,l),a): print('%08X %s %s'%(i.address,i.mnemonic,i.op_str))
