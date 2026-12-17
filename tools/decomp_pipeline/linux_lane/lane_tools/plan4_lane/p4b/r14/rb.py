import struct,sys
d=open('/tmp/claude-0/s/998039617953/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; osz=struct.unpack_from('<H',d,pe+20)[0]
o=pe+24+osz; secs=[]
for i in range(ns):
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); secs.append((va,vs,rp)); o+=40
def rd(a,n):
    v=a-0x400000
    for va,vs,rp in secs:
        if va<=v<va+vs: return d[rp+v-va:rp+v-va+n]
for a in sys.argv[2:]: print(a, rd(int(a,16),int(sys.argv[1])).hex())
