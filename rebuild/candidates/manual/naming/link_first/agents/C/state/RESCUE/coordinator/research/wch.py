import sys,struct,re
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+o+40*i) for i in range(n)]
name,vs,va,rs,ro=secs[0]; code=d[ro:ro+rs]; base=0x400000+va
def at(a,l): return code[a-base:a-base+l]
T=0x5123A0; body=at(T,32); print('body',body.hex())
calls=[base+m.start() for m in re.finditer(b'\xe8',code) if m.start()+5<=len(code) and (base+m.start()+5+struct.unpack_from('<i',code,m.start()+1)[0])&0xffffffff==T]
print('E8 callers',[hex(c) for c in calls])
jm=[hex(base+m.start()) for m in re.finditer(b'\xe9',code) if m.start()+5<=len(code) and (base+m.start()+5+struct.unpack_from('<i',code,m.start()+1)[0])&0xffffffff==T]
print('E9',jm); print('pointer refs',d.count(struct.pack('<I',T)))
i=-1;c=[]
while (i:=code.find(body,i+1))>=0: c.append(hex(base+i))
print('identical bodies',c)
