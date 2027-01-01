"""ds.py ADDR:LEN.. : Fable.exe disassembly"""
import os,struct,sys,capstone
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
def rd(va,l):
    r=va-0x400000
    for i in range(n):
        nm,vs,v,rs,rp=struct.unpack_from('<8sIIII',d,o+40*i)
        if v<=r<v+rs: return d[rp+r-v:rp+r-v+l]
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for x in sys.argv[1:]:
    a,l=x.split(':'); print('==',a); print(' ; '.join('%x %s %s'%(i.address&0xffff,i.mnemonic,i.op_str.replace('dword ptr ','')) for i in c.disasm(rd(int(a,16),int(l)),int(a,16))))
