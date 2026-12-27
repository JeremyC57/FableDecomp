import sys,struct
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<IIII',d,pe+24+o+40*i+8) for i in range(n)]
def off(a):
    r=a-0x400000
    for vs,va,rs,ro in secs:
        if va<=r<va+max(vs,rs) and r-va<rs: return ro+r-va
def u(a):
    x=off(a); return struct.unpack_from('<I',d,x)[0] if x is not None else 0
for q in sys.argv[2:]:
    a=int(q,16); c=u(a-4); t=u(c+12) if off(c) else 0; x=off(t+8) if t else None
    print(q,'offset',u(c+4) if off(c) else None,d[x:d.index(b'\0',x)].decode('latin1') if x else 'no RTTI')
    if x:
        h=u(c+16); k=u(h+8); b=u(h+12)
        for i in range(min(k,12)):
            e=u(b+4*i); y=off(u(e)+8); print('    base',d[y:d.index(b'\0',y)].decode('latin1'),'at',u(e+8))
