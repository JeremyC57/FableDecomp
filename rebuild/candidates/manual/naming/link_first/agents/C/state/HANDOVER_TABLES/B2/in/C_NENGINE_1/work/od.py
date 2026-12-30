import sys,re,struct
X='SCRATCH/lanes/CB3/ne1/'
sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control');import fill_bytes as F
from capstone import *
r=sys.argv[1];lf=sys.argv[2] if len(sys.argv)>2 else re.search(r'^// Leaf: *(\S+)',open(X+'src/%s.cpp'%r).read(),re.M)[1]
d,sec,sy=F.read(X+'obj/n/%s.obj'%r)
for c in sy.values():
    if c[2]>0 and c[0].startswith(lf) and c[1]==0:
        h=sec[c[2]-1];b=d[h[4]:h[4]+h[3]];rel={struct.unpack_from('<I',d,h[5]+10*k)[0]:sy[struct.unpack_from('<I',d,h[5]+10*k+4)[0]][0] for k in range(h[7])}
        print(c[0][:200],len(b))
        for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(b,0):print('%x %s %s %s'%(i.address,i.mnemonic,i.op_str,next((rel[x][:110] for x in range(i.address,i.address+i.size) if x in rel),'')))
