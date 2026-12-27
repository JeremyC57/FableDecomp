"""dis.py 0xVA LEN.. : listing of Fable.exe"""
import os,sys,struct,capstone
S=os.environ['S']; d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
o=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,o+6)[0]; so=o+24+struct.unpack_from('<H',d,o+20)[0]
def at(va,l):
    for i in range(n):
        vs,v,rs,ro=struct.unpack_from('<IIII',d,so+40*i+8)
        if v<=va-0x400000<v+rs: return d[ro+va-0x400000-v:][:l]
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); a=sys.argv[1:]
for x,l in zip(a[::2],a[1::2]):
    print('==',x)
    for i in m.disasm(at(int(x,16),int(l)),int(x,16)): print('%08x %s %s'%(i.address,i.mnemonic,i.op_str))
