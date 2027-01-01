"""lst.py OBJ SUBSTR [VA len]: listing of the object's function next to Fable.exe's (text after text)"""
import sys,os,struct,capstone
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); A=sys.argv[:]; sys.argv=['x']; exec(src[:src.index('\nimport re')])
E=open(os.environ['FABLE_EXE'],'rb').read(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
f=funcs(A[1]); k=[x for x in f if all(y in x for y in A[2].split('&'))]
for x in k[:3]:
    s,b,R=f[x]; r=dict(R); print('==',x[:150],len(b))
    for i in md.disasm(b,0): print('%3x %-22s %s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str,' '.join(r[o][:60] for o in range(i.address,i.address+i.size) if o in r)))
if len(A)>3:
    va=int(A[3],16); n=int(A[4]); p=struct.unpack_from('<I',E,60)[0]; so=p+24+struct.unpack_from('<H',E,p+20)[0]; vs,v,rs,ro=struct.unpack_from('<IIII',E,so+8); print('== retail',A[3])
    for i in md.disasm(E[ro+va-0x400000-v:ro+va-0x400000-v+n],va): print('%3x %-22s %s %s'%(i.address-va,i.bytes.hex(),i.mnemonic,i.op_str))
