import struct,os,capstone
S=os.environ['S'];d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+max(vs,rs): return ro+va-0x400000-rv
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
# all functions between c3efa0 and c3fe00 by 16-align after int3/ret
a=0xc3ee00
prev=None
while a<0xc3ff00:
    b=d[off(a):off(a)+16]
    p=d[off(a)-1]
    if (p in (0xcc,0x90)) or d[off(a)-3]==0xc2 or p==0xc3:
        i=[x for x in md.disasm(d[off(a):off(a)+32],a)][:4]
        print('%x'%a,' | '.join(x.mnemonic+' '+x.op_str for x in i)[:120])
    a+=16
