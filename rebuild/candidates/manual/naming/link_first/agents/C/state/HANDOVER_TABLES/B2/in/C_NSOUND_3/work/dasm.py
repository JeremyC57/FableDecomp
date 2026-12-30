"""dasm.py ROW..: own function of obj/n/ROW.obj, with the names of its relocations"""
import sys,os; L='SCRATCH/lanes/CD2/'; sys.path.insert(0,L+'x5'); import fn,capstone,re
NM=dict(l.rstrip('\n').split('\t') for l in open(L+'n3/names.tsv')); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for r in sys.argv[1:]:
    b,R=fn.fn(L+f'n3/obj/n/{r}.obj',NM[r]); R={o:n for o,n,_ in R}; print('==',r)
    for z in c.disasm(bytes(b),0):
        n=[R[o] for o in range(z.address,z.address+z.size) if o in R]; print('%x %s %s %s'%(z.address,z.mnemonic,z.op_str.replace('dword ptr ','').replace('word ptr','w'),' '.join(re.sub(r'@@.*','',x) for x in n)))
