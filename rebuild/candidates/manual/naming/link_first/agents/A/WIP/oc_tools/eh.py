import struct,os,capstone
S=os.environ['S'];d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+max(vs,rs): return ro+va-0x400000-rv
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
r=0
for x in md.disasm(d[off(0x998250):off(0x998250)+0x700],0x998250):
    if 'fs:' in x.op_str or x.mnemonic in('call','ret') : print('%x %s %s'%(x.address,x.mnemonic,x.op_str))
    if x.mnemonic=='int3': break
