# disc.py OBJ NAMEPREFIX [ADDR LEN]: disassembles a copy of an object and the home in Fable.exe
from lib import *
from neqx import read
import capstone,struct
S,Y=read(sys.argv[1]); y=[y for y in Y if y[2]>0 and y[0].startswith(sys.argv[2])][0]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); s=S[y[2]]; print(y[0][:120]); r={k:n for k,n,t in s[2]}
b=[x for x in s if isinstance(x,(bytes,bytearray))][0]
for i in md.disasm(bytes(b[y[1]:]),0): print('%4x %-22s %s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str,' '.join(n[:60] for k,n in r.items() if i.address<=k-y[1]<i.address+i.size)))
if len(sys.argv)>3:
    a=int(sys.argv[3],16); n=int(sys.argv[4]); c=b''.join(struct.pack('<I',dw(a+j)) for j in range(0,n+3,4))[:n]
    print('--home'); [print('%4x %-22s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str)) for i in md.disasm(c,a)]
