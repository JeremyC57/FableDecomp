# rdx.py ADDR:LEN.. : reads Fable.exe: d ADDR = 4 dwords, c ADDR LEN = call targets of the bytes with their names on self_symbols
import struct,sys,os
x=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def rd(v,c):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r<va+max(vs,rs): return x[rp+r-va:rp+r-va+c]
for a in sys.argv[1:]:
    v,n=a.split(':'); v=int(v,16); n=int(n)
    if v>=0x121e000: print(hex(v),[hex(q) for q in struct.unpack('<%dI'%n,rd(v,4*n))])
    else:
        b=rd(v,n); print(hex(v),b.hex(),[hex(v+i+5+struct.unpack_from('<i',b,i+1)[0]) for i in range(n-4) if b[i] in(0xe8,0xe9) and abs(struct.unpack_from('<i',b,i+1)[0])<0xc00000])
