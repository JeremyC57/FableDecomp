# libtypes.py LIB CLASS.. : member attributes of a class from the CodeView type records (.debug$T) of a library's objects; bit 0x100 = compiler-generated
import sys,struct
d=open(sys.argv[1],'rb').read(); want=[x.encode() for x in sys.argv[2:]]; p=8; ln=b''; seen={}
def cstr(b,o): e=b.index(b'\0',o); return b[o:e],e+1
def num(b,o):
    v=struct.unpack_from('<H',b,o)[0]; o+=2
    if v<0x8000: return v,o
    return 0,o+{0x8000:1,0x8001:2,0x8002:2,0x8003:4,0x8004:4}.get(v,4)
def fl(R,ix):
    b=R.get(ix); out=[]
    if not b: return out
    o=2
    while o<len(b):
        if b[o]>=0xf0: o+=b[o]&15 or 1; continue
        k=struct.unpack_from('<H',b,o)[0]
        if k==0x1511:
            a,t=struct.unpack_from('<HI',b,o+2); o+=8; v=None
            if (a>>2)&7 in (4,6): v=struct.unpack_from('<I',b,o)[0]; o+=4
            n,o=cstr(b,o); out.append((n,a,v))
        elif k==0x150f:
            c,m=struct.unpack_from('<HI',b,o+2); n,o=cstr(b,o+8); r=R.get(m,b''); q=2
            while q+8<=len(r):
                a,_,t=struct.unpack_from('<HHI',r,q); q+=8; v=None
                if (a>>2)&7 in (4,6): v=struct.unpack_from('<I',r,q)[0]; q+=4
                out.append((n,a,v))
        elif k==0x150d: _,o=num(b,o+8); n,o=cstr(b,o)
        elif k==0x1400: _,o=num(b,o+8)
        elif k==0x150e: n,o=cstr(b,o+8)
        elif k==0x1409: o+=8
        elif k==0x1510: n,o=cstr(b,o+8)
        elif k==0x1502: _,o=num(b,o+4); n,o=cstr(b,o)
        elif k==0x1404: out+=fl(R,struct.unpack_from('<I',b,o+4)[0]); o+=8
        elif k in(0x1401,0x1402): _,o=num(b,o+12); _,o=num(b,o)
        else: out.append((b'?? record %x'%k,0,None)); break
    return out
while p<len(d):
    h=d[p:p+60]; n=h[:16].rstrip(); sz=int(h[48:58]); b=d[p+60:p+60+sz]; p+=60+sz+(sz&1)
    if n==b'//': ln=b; continue
    if n==b'/' or len(b)<20 or struct.unpack_from('<H',b,0)[0]!=0x14c: continue
    if n[:1]==b'/': o=int(n[1:]); n=ln[o:ln.index(b'\0',o)]
    ns=struct.unpack_from('<H',b,2)[0]; oh=struct.unpack_from('<H',b,16)[0]
    for i in range(ns):
        s=b[20+oh+40*i:60+oh+40*i]
        if s[:8]!=b'.debug$T': continue
        L,O=struct.unpack_from('<II',s,16); t=b[O:O+L]; q=4; ix=0x1000; R={}
        while q+4<=len(t): l=struct.unpack_from('<H',t,q)[0]; R[ix]=t[q+2:q+2+l]; ix+=1; q+=2+l
        for r in R.values():
            if struct.unpack_from('<H',r,0)[0] in(0x1504,0x1505):
                cnt,pr,f=struct.unpack_from('<HHI',r,2)
                _,o=num(r,18); nm,_=cstr(r,o)
                if nm in want and f and not pr&0x80:
                    m=tuple((x.decode(),hex(a),v) for x,a,v in fl(R,f)); seen.setdefault((nm,m),[]).append(n.decode().split('\\')[-1])
for (nm,m),o in seen.items():
    print('==',nm.decode(),'in',', '.join(sorted(set(o))))
    for x,a,v in m: print('   %-34s %-6s %s%s'%(x,a,'COMPILER-GENERATED' if int(a,16)&0x100 else 'written','' if v is None else ' slot +%x'%v))
