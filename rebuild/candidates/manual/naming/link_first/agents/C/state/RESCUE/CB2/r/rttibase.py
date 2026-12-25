import os,struct,sys
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
secs=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def off(a):
    r=a-0x400000
    for vs,va,rs,rp in secs:
        if va<=r<va+rs: return rp+r-va
def u(a): return struct.unpack_from('<I',x,off(a))[0]
def s(a):
    p=off(a); return x[p:x.index(b'\0',p)].decode()
for t in sys.argv[1:]:
    v=int(t,16); col=u(v-4); h=u(col+16); k=u(h+8); arr=u(h+12); print(t,[s(u(u(arr+4*i))+8) for i in range(k)])
