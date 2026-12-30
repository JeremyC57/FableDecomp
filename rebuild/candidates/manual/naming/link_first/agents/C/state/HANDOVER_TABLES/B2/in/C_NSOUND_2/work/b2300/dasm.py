import sys
sys.path.insert(0,'SCRATCH/lanes/CD2/x5')
import fn, capstone
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for q in sys.argv[1:]:
    a,n=q.split(':'); a=int(a,16); n=int(n); print('---- %08x'%a)
    for i in m.disasm(bytes(fn.rd(a,n)),a): print('%08x %s %s'%(i.address,i.mnemonic,i.op_str))
