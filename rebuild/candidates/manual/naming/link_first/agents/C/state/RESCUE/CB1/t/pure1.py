import struct
b=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<8s4I',b,o+40*i) for i in range(n)]
def rd(a,k):
    for nm,vs,va,rs,rp in sec:
        if va<=a-0x400000<va+max(vs,rs): return b[rp+a-0x400000-va:][:k]
dw=lambda a: struct.unpack('<I',rd(a,4))[0]
T=[(va+0x400000,b[rp:rp+rs]) for nm,vs,va,rs,rp in sec if nm.startswith(b'.text')][0]
# every address stored: any dword in text equal to a data address
refs={}
base,t=T
import re
lo,hi=0x12B2000,0x12BA000
for i in range(len(t)-4):
    v=struct.unpack_from('<I',t,i)[0]
    if lo<=v<hi: refs.setdefault(v,[]).append(base+i)
P=0xbfea08
one=[]
for a in range(lo,hi,4):
    if dw(a)==P and a in refs and (dw(a+4)!=P or a+4 in refs) :
        k=1
        while a+4*k not in refs and 0x401000<=dw(a+4*k)<0x1200000 and k<40:k+=1
        one.append((a,k)); print(hex(a),'slots',k,'refs',[hex(x) for x in refs[a]][:4],'next',hex(a+4*k),[hex(dw(a+4*k+4*j)) for j in range(3)],[hex(x) for x in refs.get(a+4*k,[])][:3])
print('---- around the two')
for c in (0x12b32cc,0x12b93dc):
    for a in range(c-0x28,c+0x18,4): print(hex(a),hex(dw(a)),[hex(x) for x in refs.get(a,[])][:4])
    print()
