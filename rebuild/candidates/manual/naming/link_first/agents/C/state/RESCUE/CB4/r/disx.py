import sys,capstone
d=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
import struct
pe=struct.unpack('<I',d[60:64])[0]; n=struct.unpack('<H',d[pe+6:pe+8])[0]; o=pe+24+struct.unpack('<H',d[pe+20:pe+22])[0]
S=[struct.unpack('<8sIIII',d[o+40*i:o+40*i+24]) for i in range(n)]
va=int(sys.argv[1],16); ln=int(sys.argv[2])
for nm,vs,rva,rs,ro in S:
    if rva<=va-0x400000<rva+vs: off=va-0x400000-rva+ro
for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(d[off:off+ln],va): print('%x %s %s'%(i.address,i.mnemonic,i.op_str))
