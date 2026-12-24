"""objdis.py OBJ REGEX: disassembly of matching .text COMDATs"""
import sys,struct,re,capstone
d=open(sys.argv[1],'rb').read(); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
def nm(o):
    if d[o:o+4]==b'\0\0\0\0':
        p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
    return d[o:o+8].rstrip(b'\0').decode('latin1')
i=0; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
while i<ns:
    n=nm(st+18*i); v,s,t,c,a=struct.unpack_from('<IhHBB',d,st+18*i+8); i+=1+a
    if c==2 and s>0 and re.search(sys.argv[2],n):
        o=20+40*(s-1); sz,rp=struct.unpack_from('<II',d,o+16); print('==',n,sz)
        for x in md.disasm(d[rp:rp+sz],0): print('  %x %s %s'%(x.address,x.mnemonic,x.op_str))
