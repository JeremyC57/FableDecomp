import sys, os, struct, capstone
EXE=os.environ['FABLE_EXE']; d=open(EXE,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+oh+40*i; name=d[o:o+8].rstrip(b'\0').decode(); vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8); secs.append((name,0x400000+va,vs,ro,rs))
def rd(a,n):
    for nm,va,vs,ro,rs in secs:
        if va<=a<va+vs: return d[ro+a-va:ro+a-va+n]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
if __name__=='__main__':
    a=int(sys.argv[1],16); n=int(sys.argv[2],0) if len(sys.argv)>2 else 64
    for i in md.disasm(rd(a,n),a): print('%08x  %-20s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str))
