"""qdis.py ROW: unified diff of the disassembly of the own function, q/ROW.h.obj against q/ROW.n.obj (own name = // Leaf of q/ROW.cpp)"""
import sys,os,re,difflib; L,LT=(os.environ[k] for k in('L','LT')); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC
from capstone import *
def dis(p,n):
    s,y=DC.read(p)
    for k,i in DC._key(s).items():
        if k[1].startswith('.text') and n in (k[2] or ''):
            R={r[0]:y[r[1]]['name'][:70] for r in s[i]['rel']}; o=[]
            for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(s[i]['raw'],0):
                m=[R[a] for a in range(x.address,x.address+x.size) if a in R]; o.append('%s %s %s'%(x.mnemonic,re.sub('0x[0-9a-f]+$','',x.op_str) if x.mnemonic[0]=='j' else x.op_str,' '.join(m)))
            return o
r,n=sys.argv[1:3]; h=n
print('\n'.join(difflib.unified_diff(dis(f'{L}/q/{r}.h.obj',h),dis(f'{L}/q/{r}.n.obj',n),lineterm='',n=3)))
