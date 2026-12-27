# rdis.py ADDR.. : disassembly of Fable.exe from ADDR to the first int3 after a ret (max 0x400 bytes)
import struct,capstone,sys
b=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); pe=struct.unpack_from('<I',b,60)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]; vs,va,rs,rp=struct.unpack_from('<IIII',b,so+8)
for x in sys.argv[1:]:
    a=int(x,16); print('==',x); r=False
    for q in md.disasm(b[rp+a-0x400000-va:rp+a-0x400000-va+0x400],a):
        if q.mnemonic=='int3' or (r and q.mnemonic=='nop'): break
        print('%x'%(q.address-a),q.mnemonic,q.op_str); r=q.mnemonic=='ret'
