import sys,struct
d=open(sys.argv[1],'rb').read()
pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(a):
    r=a-0x400000
    for _,vs,v,rs,p in S:
        if v<=r<v+rs: return p+r-v
def va(f):
    for _,vs,v,rs,p in S:
        if p<=f<p+rs: return 0x400000+v+f-p
def u(a): return struct.unpack_from('<I',d,off(a))[0]
def name(t):
    td=u(u(t-4)+12); s=off(td)+8; return d[s:d.index(b'\0',s)].decode()
for t in sys.argv[2:]:
    if t.startswith('.?'):
        i=d.find(t.encode()+b'\0'); td=va(i)-8; w=struct.pack('<I',td); j=d.find(w)
        while j>=0:
            c=va(j)-12 if va(j) else 0
            if c and off(c):
                k=d.find(struct.pack('<I',c))
                while k>=0:
                    if va(k): print(t,'table',hex(va(k)+4),'slot0',hex(u(va(k)+4)))
                    k=d.find(struct.pack('<I',c),k+1)
            j=d.find(w,j+1)
    else: print(t,name(int(t,16)))
