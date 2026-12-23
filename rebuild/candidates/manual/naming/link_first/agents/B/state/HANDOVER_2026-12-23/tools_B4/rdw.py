import struct,sys
E=open('/opt/fable_retail/Fable.exe','rb').read()
pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; o=pe+24+struct.unpack_from('<H',E,pe+20)[0]
S=[struct.unpack_from('<IIII',E,o+40*i+8) for i in range(n)]
def rd(v,k):
    r=v-0x400000
    for vs,va,rs,rp in S:
        if va<=r<va+max(vs,rs): return struct.unpack_from('<%dI'%k,E,rp+r-va)
for a in sys.argv[1:]: x,k=a.split(':'); print(x,' '.join('%08x'%y for y in rd(int(x,16),int(k))))
