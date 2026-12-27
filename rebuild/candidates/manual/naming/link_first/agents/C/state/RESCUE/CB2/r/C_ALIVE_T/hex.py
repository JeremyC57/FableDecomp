# hex.py OBJ PREFIX.. : disassembly of the object's functions with call names
import struct,sys,capstone
b=open(sys.argv[1],'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; N={}; own={}; i=0
while i<ny:
    o=sp+18*i; n=b[o:o+8]; n=(b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0',1)[0] if n[:4]==b'\0'*4 else n.rstrip(b'\0')).decode('latin-1'); s=struct.unpack_from('<h',b,o+12)[0]; N[i]=n
    if s>0 and any(n.startswith(p) for p in sys.argv[2:]): own[n]=s
    i+=1+b[o+17]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for n,s in own.items():
    h=20+40*(s-1); sz,rd,rp=struct.unpack_from('<III',b,h+16); nr,=struct.unpack_from('<H',b,h+32); print('==',n,sz)
    r={struct.unpack_from('<I',b,rp+10*k)[0]:N[struct.unpack_from('<I',b,rp+10*k+4)[0]] for k in range(nr)}
    for q in md.disasm(b[rd:rd+sz],0): print(hex(q.address),q.mnemonic,q.op_str,' '.join(v[:60] for a,v in r.items() if q.address<=a<q.address+q.size))
