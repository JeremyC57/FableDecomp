import sys,os; sys.path.insert(0,os.environ['X']+'/k'); os.chdir(os.environ['X']+'/k')
from prove import read,func
from capstone import *
o,s=sys.argv[1:3]; n=dict(secs=read(o)); nm=[x[0] for z in n['secs'] if z[0].startswith('.text') for x in z[3] if x[0].startswith(s)]
for s in nm[:1]:
    b,r=func(n,s); R={q[0]:q[2] for q in r}; print(s,len(b))
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(b,0): print('  %x %s %s %s'%(i.address,i.mnemonic,i.op_str,next((R[k][:90] for k in R if i.address<=k<i.address+i.size),'')))
