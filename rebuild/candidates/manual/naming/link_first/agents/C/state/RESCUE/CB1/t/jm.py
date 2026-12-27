# jm.py ADDR... : first 5 bytes of Fable.exe at ADDR as a jump/call target; also every `jmp`/`call` in .text to the address (--to)
import os,sys,struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def at(v,k):
    for vs,va,rs,rp in S:
        if va<=v-0x400000<va+rs: return d[rp+v-0x400000-va:][:k]
vs,va,rs,rp=S[0]; t=d[rp:rp+rs]
for a in sys.argv[1:]:
    a=int(a,16); b=at(a,5); print('%08x'%a,b[0]==0xe9 and 'jmp %08x'%(a+5+struct.unpack('<i',b[1:])[0]) or b.hex())
    for op in (0xe8,0xe9):
        i=t.find(bytes([op]))
        while i>=0:
            if i+5<=len(t) and 0x400000+va+i+5+struct.unpack_from('<i',t,i+1)[0]==a: print('   ','call' if op==0xe8 else 'jmp','at %08x'%(0x400000+va+i))
            i=t.find(bytes([op]),i+1)
    w=struct.pack('<I',a); i=d.find(w)
    while i>=0:
        for vs2,va2,rs2,rp2 in S:
            if rp2<=i<rp2+rs2: print('    word at %08x'%(0x400000+va2+i-rp2))
        i=d.find(w,i+1)
