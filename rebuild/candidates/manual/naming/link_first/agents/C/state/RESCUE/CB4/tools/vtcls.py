"""vtcls.py ADDR...: class tables (stored addresses) that hold each function, slot, and the RTTI class of the table"""
import struct,sys,glob
d=open(glob.glob('/tmp/claude-0/s/912842151751/scratchpad/dl/game/*/Fable.exe')[0],'rb').read()
pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(v):
    r=v-0x400000
    for vs,va,rs,rp in S:
        if va<=r<va+rs: return rp+r-va
def va(f):
    for vs,v,rs,rp in S:
        if rp<=f<rp+rs: return 0x400000+v+f-rp
def rd(v):
    f=off(v); return struct.unpack_from('<I',d,f)[0] if f is not None else None
def cls(t):
    try:
        col=rd(t-4); td=rd(col+12); f=off(td+8); return d[f:d.index(b'\0',f)].decode()
    except Exception: return None
for a in sys.argv[1:]:
    t=int(a,16); p=struct.pack('<I',t); i=d.find(p); r=[]
    while i!=-1:
        v=va(i)
        if v:
            for k in range(0,60):
                c=cls(v-4*k)
                if c and c.startswith('.?A'): r.append('%08x slot %d %s'%(v-4*k,k,c)); break
            else: r.append('%08x ?'%v)
        i=d.find(p,i+1)
    print('%08x'%t,' | '.join(r) or 'none')
