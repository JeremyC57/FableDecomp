# dis.py OBJ SUBSTR: disassembly of the text sections whose name contains SUBSTR, with relocation names
import sys,os
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32); s,y=DC.read(sys.argv[1])
for k,i in DC._key(s).items():
    if sys.argv[2] in str(k[2]) and k[1].startswith('.text'):
        R={a:y[b]['name'] for a,b,c in s[i]['rel']}; print(k[2],s[i]['size'])
        for x in md.disasm(bytes(s[i]['raw']),0): print('  %4x %s %s %s'%(x.address,x.mnemonic,x.op_str,' '.join(n for a,n in R.items() if x.address<=a<x.address+x.size)))
