# xdis.py ADDR [N]: disassembles N bytes of Fable.exe at ADDR (default 64)
import os,sys,struct,capstone
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
a=int(sys.argv[1],16); k=int(sys.argv[2]) if len(sys.argv)>2 else 64
for i in range(n):
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8)
    if va<=a-0x400000<va+rs:
        for x in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(d[rp+a-0x400000-va:][:k],a): print('%08x %s %s'%(x.address,x.mnemonic,x.op_str))
