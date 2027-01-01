import struct,os,capstone,sys
p=os.environ['S']+'/pdb/debug tlc/FableWin.exe'; f=open(p,'rb'); h=f.read(4096); e=struct.unpack_from('<I',h,0x3c)[0]; n=struct.unpack_from('<H',h,e+6)[0]; s=e+24+struct.unpack_from('<H',h,e+20)[0]
def rd(va,k):
    for i in range(n):
        vs,rv,rs,ro=struct.unpack_from('<4I',h,s+40*i+8)
        if rv<=va-0x400000<rv+max(vs,rs): f.seek(ro+va-0x400000-rv); return f.read(k)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
va,k,lo,hi=[int(x,16) for x in sys.argv[1:5]]
for i in md.disasm(rd(va,k),va):
    if lo<=i.address<=hi: print('  %x %s %s'%(i.address,i.mnemonic,i.op_str))
