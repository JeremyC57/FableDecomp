import sys,subprocess,os
from capstone import *
L=os.environ['L'];md=Cs(CS_ARCH_X86,CS_MODE_32)
for s in sys.argv[2:]:
    o=L+'/v12/sdk.bin';r=subprocess.run(['python3',L+'/v12/cs/rel.py',sys.argv[1],s,o],capture_output=True,text=True).stdout;print('==',r.strip().replace('\n',' ; '))
    for i in md.disasm(open(o,'rb').read(),0): print('  %x %s %s'%(i.address,i.mnemonic,i.op_str))
