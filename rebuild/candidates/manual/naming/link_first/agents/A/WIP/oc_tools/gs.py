import struct,sys,glob,os
S=os.environ['S']
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    r=va-0x400000
    for nm,vs,rv,rs,ro in sec:
        if rv<=r<rv+max(vs,rs): return ro+r-rv
try: import capstone
except ImportError: capstone=None
for a in (0x596cce,0x597006,0x599d5c,0x599e3f):
    b=d[off(a):off(a)+0x400]
    print(hex(a), b[:48].hex())
    if capstone:
        md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
        for k,i in enumerate(md.disasm(b,a)):
            if k<16 or i.mnemonic in('call','ret') : print('  %x %s %s'%(i.address,i.mnemonic,i.op_str))
            if i.mnemonic=='ret': break
