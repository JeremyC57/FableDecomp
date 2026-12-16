import sys,struct,os,capstone
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[]
for i in range(ns):
    q=so+40*i; vsz,va,rs,rp=struct.unpack_from('<IIII',E,q+8); SEC.append((va+0x400000,rs,rp))
def rd(a,k):
    for v,rs,rp in SEC:
        if v<=a<v+rs: return E[rp+a-v:rp+a-v+k]
a=int(sys.argv[1],16); n=int(sys.argv[2])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for i in md.disasm(rd(a,n),a): print('%08x %-20s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str))
