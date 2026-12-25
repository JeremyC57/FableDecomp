# rttih.py VT.. : class hierarchy (RTTI) of a table of Fable.exe
import sys,os,struct
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
sec=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def f(a):
    a-=0x400000
    for vs,va,rs,rp in sec:
        if va<=a<va+max(vs,rs): return a-va+rp
u=lambda a:struct.unpack_from('<I',x,f(a))[0]
def s(a): q=f(a); return x[q:x.index(b'\0',q)].decode('latin1')
for v in sys.argv[1:]:
    c=u(int(v,16)-4); h=u(c+16); k=u(h+8); b=u(h+12); print(v,' : '.join('%s+%x'%(s(u(u(b+4*i))+8),u(u(b+4*i)+8)) for i in range(k)))
