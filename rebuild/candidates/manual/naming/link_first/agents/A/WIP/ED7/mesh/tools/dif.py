import sys,os
sys.argv=[sys.argv[0]]+sys.argv[1:]; ARGS_=sys.argv[:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']+'/used'); from show import *
import capstone
o=Ob(ARGS_[1]); pre=ARGS_[2]; va=int(ARGS_[3],16); f=next(f for f in o.fn if f.startswith(pre)); b,rl=o.code(f)[:2]; b=bytes(b)
import struct
X=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',X,0x3c)[0]; n=struct.unpack_from('<H',X,e+6)[0]; s=e+24+struct.unpack_from('<H',X,e+20)[0]
for i in range(n):
    vs,rv,rs,ro=struct.unpack_from('<4I',X,s+40*i+8)
    if rv<=va-0x400000<rv+vs: r=X[ro+va-0x400000-rv:][:len(b)]
m=set(k for q,y,t in rl for k in range(q,q+4)); d=[i for i in range(len(b)) if b[i]!=r[i] and i not in m]; print(len(b),len(d),d[:60])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
if d:
    for nm,x in (('ours',b),('exe',r)):
        print(nm); [print('  %x %s %s'%(i.address,i.mnemonic,i.op_str)) for i in md.disasm(x,0) if any(-14<=i.address-z<=4 for z in d)]
