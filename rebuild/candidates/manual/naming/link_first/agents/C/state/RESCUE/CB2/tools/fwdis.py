# fwdis.py ADDR LEN .. : disassembly of FableWin.exe (the debug build), jumps and calls with their targets
import struct,capstone,sys
b=open('/tmp/claude-0/s/912842151751/scratchpad/pdb/debug tlc/FableWin.exe','rb').read(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]; base=struct.unpack_from('<I',b,pe+52)[0]
def off(a):
    for i in range(n):
        vs,va,rs,rp=struct.unpack_from('<IIII',b,so+40*i+8)
        if va<=a-base<va+max(vs,rs): return a-base-va+rp
for i in range(1,len(sys.argv),2):
    a=int(sys.argv[i],16); l=int(sys.argv[i+1]); print('==',sys.argv[i])
    for q in md.disasm(b[off(a):off(a)+l],a): print('%x %s %s'%(q.address-a,q.mnemonic,q.op_str if q.mnemonic!='call' and q.mnemonic[0]!='j' else q.op_str if q.mnemonic=='call' else '%x'%(int(q.op_str,16)-a)))
