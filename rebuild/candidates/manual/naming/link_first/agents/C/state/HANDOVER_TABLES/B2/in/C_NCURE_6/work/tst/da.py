import sys;A=sys.argv[1:];sys.argv=['x'];sys.path.insert(0,'.')
from ext import *
def show(r,*at,w=0x18):
    o='obj/n/%s.obj'%r;d,R=fn.fn(o,own_name(o,r));m={a:b for a,b,c in R}
    cs=Cs(CS_ARCH_X86,CS_MODE_32);I=list(cs.disasm(bytes(d),0));P=[int(x,16) for x in at];last=None
    for z in I:
        if any(p-w<=z.address<=p+w//2 for p in P):
            if last is not None and z.address!=last:print('   ..')
            last=z.address+z.size
            print('%s%x %s %s  %s'%('>' if z.address in P else ' ',z.address,z.mnemonic,z.op_str,next((m[q] for q in range(z.address,z.address+z.size) if q in m),'')[:90]))
for a in A:
    q=a.split(':');print('==',q[0]);show(q[0],*q[1].split(','),w=int(q[2],16) if len(q)>2 else 0x18)
