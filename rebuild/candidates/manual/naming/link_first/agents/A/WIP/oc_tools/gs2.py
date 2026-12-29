import struct,os,capstone
S=os.environ['S']
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    r=va-0x400000
    for nm,vs,rv,rs,ro in sec:
        if rv<=r<rv+max(vs,rs): return ro+r-rv
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a in (0x5955ab,0x596cce,0x597006,0x599d5c,0x599e3f):
    b=d[off(a):off(a)+0xc00]; cook=[];gpn=[];end=None
    for i in md.disasm(b,a):
        if '0x139c8a8' in i.op_str: cook.append('%x %s %s'%(i.address,i.mnemonic,i.op_str))
        if i.mnemonic=='call' and i.op_str=='0xbfe9f9': cook.append('%x check'%i.address)
        if i.mnemonic=='call' and i.op_str=='0x5955ab': gpn.append('%x'%i.address)
        if i.mnemonic=='ret': end=i.address+i.size; break
    print(hex(a),'first ret end',hex(end or 0),'cookie',cook,'calls GetProfileNames',gpn)
