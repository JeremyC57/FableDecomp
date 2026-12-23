# tpim.py CLASS : constructors of a class in the raw TPI streams, with the attribute word (0x100 = compiler-generated)
import struct,sys
def load(p):
    d=open(p,'rb').read(); ver,hs,lo,hi,n=struct.unpack_from('<IIIII',d,0); o=hs; T={}; i=lo
    while i<hi:
        l=struct.unpack_from('<H',d,o)[0]; T[i]=d[o+2:o+2+l]; o+=2+l; i+=1
    return T
def num(b,o):
    v=struct.unpack_from('<H',b,o)[0]
    if v<0x8000: return v,o+2
    return {0x8000:(struct.unpack_from('<b',b,o+2)[0],o+3),0x8001:(struct.unpack_from('<h',b,o+2)[0],o+4),0x8002:(struct.unpack_from('<H',b,o+2)[0],o+4),0x8003:(struct.unpack_from('<i',b,o+2)[0],o+6),0x8004:(struct.unpack_from('<I',b,o+2)[0],o+6)}[v]
def st(b,o):
    e=b.index(b'\0',o); return b[o:e].decode('latin1'),e+1
def args(T,t):
    r=T.get(t); 
    if not r or struct.unpack_from('<H',r)[0]!=0x1009: return '?'
    al=T[struct.unpack_from('<I',r,18)[0]]; n=struct.unpack_from('<I',al,2)[0]; return ['%x'%x for x in struct.unpack_from('<%dI'%n,al,6)]
def desc(T,t):
    t=int(t,16)
    if t<0x1000: return 'basic %x'%t
    r=T[t]; k=struct.unpack_from('<H',r)[0]
    if k==0x1002: u,a=struct.unpack_from('<II',r,2); return ('ref ' if (a>>5)&7==1 else 'ptr ')+desc(T,'%x'%u)
    if k==0x1001: u,m=struct.unpack_from('<IH',r,2); return ('const ' if m&1 else '')+desc(T,'%x'%u)
    if k in(0x1504,0x1505): v,o=num(r,18); return st(r,o)[0]
    return 'leaf %x'%k
for f in ('Ego_r','FableWin'):
    T=load('LANEROOT/p9_b4/tpi/%s.tpi'%f); C=sys.argv[1]; key=C.encode()+b'\0'
    for i,r in T.items():
        if key not in r or struct.unpack_from('<H',r)[0] not in(0x1504,0x1505): continue
        cnt,prop,fl=struct.unpack_from('<HHI',r,2); v,o=num(r,18); n,_=st(r,o)
        if n!=C or prop&0x80 or not fl: continue
        b=T[fl]; o=2; print(f,'type %x'%i,n,'size',v)
        while o<len(b):
            while o<len(b) and b[o]>=0xf0: o+=b[o]&15
            if o>=len(b): break
            k=struct.unpack_from('<H',b,o)[0]
            if k==0x1511:
                a,t=struct.unpack_from('<HI',b,o+2); q=o+8
                if (a>>2)&7 in(4,6): q+=4
                n,o=st(b,q)
                if n in (C.split('::')[-1],'~'+C.split('::')[-1]): print('  one ',n,[desc(T,x) for x in args(T,t)],'attr %#x'%a,'COMPGEN' if a&0x100 else '')
            elif k==0x150f:
                c,ml=struct.unpack_from('<HI',b,o+2); n,o=st(b,o+8)
                if n in (C.split('::')[-1],'~'+C.split('::')[-1]):
                    m=T[ml]; q=2
                    while q<len(m):
                        a,_,t=struct.unpack_from('<HHI',m,q); q+=8
                        if (a>>2)&7 in(4,6): q+=4
                        print('  list',n,[desc(T,x) for x in args(T,t)],'attr %#x'%a,'COMPGEN' if a&0x100 else '')
            elif k==0x150d: v,q=num(b,o+8); n,o=st(b,q)
            elif k==0x1400 or k==0x1409: v,q=num(b,o+8); o=q
            elif k in(0x1401,0x1402): v,q=num(b,o+12); v,o=num(b,q)
            elif k==0x140a or k==0x1409: o+=8
            elif k==0x150e or k==0x1510 : n,o=st(b,o+8)
            elif k==0x1502: v,q=num(b,o+4); n,o=st(b,q)
            elif k==0x1404: o+=8
            else: print('  leaf %x, stop'%k); break
