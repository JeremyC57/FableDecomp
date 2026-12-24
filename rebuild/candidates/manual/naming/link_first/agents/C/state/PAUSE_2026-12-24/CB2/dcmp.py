import os,sys,struct,capstone,difflib
L=os.environ['L']; exec(open(L+'/ba/c.py').read().split("X=fn(")[0])
obj,sym,va,n=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4])
F=fn(obj); k=[x for x in F if x.startswith(sym)][0]; c=bytes(F[k][0]); R=dict(F[k][1])
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; m=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
for i in range(m):
    vs,v,rs,rp=struct.unpack_from('<IIII',x,o+40*i+8)
    if v<=va-0x400000<v+vs: r=x[rp+va-0x400000-v:][:n]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
import re
def T(c,b):
    z=[]
    for i in md.disasm(c,b):
        s=i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call': s='' if s.startswith('0x') else s
        z.append(i.mnemonic+' '+s)
    return z
a,b=T(r,va),T(c,va)
print('\n'.join(difflib.unified_diff(a,b,'retail','ours',lineterm='',n=2)))
