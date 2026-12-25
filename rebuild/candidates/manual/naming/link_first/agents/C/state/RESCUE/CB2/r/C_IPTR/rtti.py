import os,struct,sys
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
s=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def f(a):
    a-=0x400000
    for vs,va,rs,rp in s:
        if va<=a<va+max(vs,rs): return a-va+rp
u=lambda a: struct.unpack_from('<I',x,f(a))[0]
for a in sys.argv[1:]:
    t=u(u(int(a,16)-4)+12); q=f(t)+8; print(a,x[q:x.index(b'\0',q)].decode())
