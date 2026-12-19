import os,sys,struct,capstone
d=open(os.environ["FABLE_EXE"],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];ns=struct.unpack_from('<H',d,pe+6)[0];oh=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+oh+i*40) for i in range(ns)]
def rd(va,n):
    r=va-0x400000
    for nm,vs,rva,rs,rp in secs:
        if rva<=r<rva+vs: return d[rp+r-rva:rp+r-rva+n]
a=int(sys.argv[1],16);n=int(sys.argv[2])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for i in md.disasm(rd(a,n),a): print(f"{i.address:08x} {i.mnemonic} {i.op_str}")
