# who.py ADDR...: every call or jump to an address in Fable.exe, and the disassembly of its first bytes
import struct,sys,capstone
b=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]
vs,v,rs,ro=sec[0]; T=b[ro:ro+rs]; B=0x400000+v; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for s in sys.argv[1:]:
    A=int(s,16); c=[hex(B+i) for i in range(rs-5) if T[i] in(0xe8,0xe9) and (B+i+5+struct.unpack_from('<i',T,i+1)[0])&0xffffffff==A]
    p=struct.pack('<I',A); w=[];i=b.find(p)
    while i>=0:
        w+=[hex(0x400000+v2+i-r2) for _,v2,s2,r2 in sec if r2<=i<r2+s2]; i=b.find(p,i+1)
    out=[]
    for i in md.disasm(T[A-B:A-B+70],A):
        out.append(i.mnemonic+' '+i.op_str)
        if i.mnemonic in('ret','jmp'): break
    print(hex(A),'calls',c[:14],'words',w[:6],'|','; '.join(out))
