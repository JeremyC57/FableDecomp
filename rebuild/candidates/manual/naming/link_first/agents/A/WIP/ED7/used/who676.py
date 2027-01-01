import os,struct,re
e=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',e,60)[0]; o=struct.unpack_from('<H',e,pe+20)[0]; va,rs,rp=struct.unpack_from('<III',e,pe+24+o+12); t=e[rp:rp+rs]; b=0x400000+va
T=[0x676a60,0x676a80,0x676aa0,0x676ab0,0x676ac0,0x676ad0,0x676af0,0x676b40,0x676b90,0x676be0,0x410620]; R={x:[0,0] for x in T}
for m in re.finditer(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f])(....))',t,re.S):
    g=(b+m.start()+len(m[1])+4+struct.unpack('<i',m[2])[0])&0xffffffff
    if g in R: R[g][0]+=1
for x in T: R[x][1]=e.count(struct.pack('<I',x))
for x in T: print('%08x: %d calls or jumps, %d stored addresses'%(x,*R[x]))
