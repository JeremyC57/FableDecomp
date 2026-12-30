"""ehs.py ROW..: for a row whose first instruction gives the start value of the exception state: is the state written again before the first call, and which call is first"""
import sys,re; L='SCRATCH/lanes/CD2/'; sys.path.insert(0,L+'x5'); import fn,capstone
NM=dict(l.rstrip('\n').split('\t') for l in open(L+'n3/names.tsv')); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def first(r):
    b,R=fn.fn(L+f'n3/obj/n/{r}.obj',NM[r]); R={o:n for o,n,_ in R}; d=0; base=None; w=None
    for z in c.disasm(bytes(b),0):
        if z.mnemonic=='push' and z.op_str=='-1' and base is None: base=d+4; d+=4; continue
        if z.mnemonic=='push': d+=4
        elif z.mnemonic=='pop': d-=4
        elif z.mnemonic=='sub' and z.op_str.startswith('esp, '): d+=int(z.op_str[5:],0)
        elif z.mnemonic=='add' and z.op_str.startswith('esp, '): d-=int(z.op_str[5:],0)
        elif z.mnemonic=='mov':
            m=re.match(r'(?:dword|byte) ptr \[esp(?: \+ (\w+))?\], (.*)',z.op_str)
            if m and base is not None and d-int(m[1] or '0',0)==base: w=(z.address,m[2])
        if z.mnemonic=='call':
            n=[R[o] for o in range(z.address,z.address+z.size) if o in R]; return w,z.address,(n or [z.op_str])[0]
if __name__=='__main__':
    for r in sys.argv[1:]: print(r,first(r))
