"""call.py DIR ROW SYMPREFIX : instructions of one function with the names of its calls"""
import os,sys,capstone
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
F=funcs('%s/on/obj/%s.obj'%(A[1],A[2])); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for k,v in F.items():
    if k.startswith(A[3]):
        R=dict(v[2]); print('==',len(v[1]),k[:100])
        for i in c.disasm(bytes(v[1]),0):
            r=next((R[o] for o in range(i.address,i.address+i.size) if o in R),None); print('%x %s %s'%(i.address,i.mnemonic,r[:70] if r else i.op_str))
