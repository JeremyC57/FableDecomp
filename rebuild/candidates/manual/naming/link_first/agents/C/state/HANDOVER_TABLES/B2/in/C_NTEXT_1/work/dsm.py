"""dis.py ROW.. : Fable.exe's own function, short form"""
import sys; sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control'); import fill_bytes as F, re
from capstone import *
exe='SCRATCH/dl/game/Fable The Lost Chapters/Fable.exe'; md=Cs(CS_ARCH_X86,CS_MODE_32)
sz={}; r=None
for l in open('SCRATCH/lanes/CB3/nx1/v1.log',encoding='latin1'):
    if l.startswith('#### '): r=l.split()[1]
    m=re.search(r'size (\d+) of',l)
    if m: sz[r]=int(m[1])
for q in sys.argv[1:]:
    print('##',q); a=int(q,16); b=F.retail(exe,q,sz.get(q,300))
    print(' ; '.join('%x: %s %s'%(i.address&0xffff,i.mnemonic,i.op_str.replace('dword ptr ','').replace('ptr ','')) for i in md.disasm(b,a)))
