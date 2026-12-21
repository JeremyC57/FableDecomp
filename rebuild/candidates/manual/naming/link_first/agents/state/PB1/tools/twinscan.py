# twinscan.py ROW CALLEE : bodies calling CALLEE that equal ROW's bytes (to its first ret) except rel32 call displacements
import os,struct,re,sys
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
for i in range(ns):
    o=pe+24+oh+40*i; nm=d[o:o+8]; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8)
    if nm.startswith(b'.text'): tb=va+0x400000; txt=d[rp:rp+rs]
def at(a,n): return txt[a-tb:a-tb+n]
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
md=Cs(CS_ARCH_X86,CS_MODE_32)
def norm(a):
    out=[];off=None
    for ins in md.disasm(at(a,200),a):
        if ins.mnemonic=='call' and ins.bytes[0]==0xe8:
            if off is None and int(ins.op_str,16)==C: off=ins.address-a
            out.append(b'\xe8????')
        else: out.append(bytes(ins.bytes))
        if ins.mnemonic=='ret': break
    return b''.join(out),off
row=int(sys.argv[1],16); C=int(sys.argv[2],16)
ref,roff=norm(row)
hits=[]
for m in re.finditer(b'\xe8',txt):
    i=m.start()
    if i+5>len(txt): break
    r=struct.unpack_from('<i',txt,i+1)[0]
    if tb+i+5+r==C and roff is not None:
        s=tb+i-roff
        if norm(s)[0]==ref: hits.append('%08x'%s)
print(sys.argv[1],sys.argv[2],' '.join(hits))
