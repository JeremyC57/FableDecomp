"""asmdiff.py OBJ1 OBJ2 SYMPREFIX : instruction diff of one function in two objects (relocation targets as names)"""
import sys,os,capstone,difflib
L=os.environ['L']; exec(open(L+'/ba/c.py').read().split("X=fn(")[0])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def T(p):
    v=[v for k,v in fn(p).items() if k.startswith(sys.argv[3])][0]; R=dict(v[1]); o=[]
    for i in md.disasm(bytes(v[0]),0):
        r=[str(R[a])[:60] for a in range(i.address,i.address+i.size) if a in R]
        t=i.mnemonic+' '+i.op_str
        if i.mnemonic[0]=='j' : t=i.mnemonic
        if r: t=i.mnemonic+' '+r[0]
        o.append(t)
    return o
for l in difflib.unified_diff(T(sys.argv[1]),T(sys.argv[2]),lineterm='',n=2): print(l)
