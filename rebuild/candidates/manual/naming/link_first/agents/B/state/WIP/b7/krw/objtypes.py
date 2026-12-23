import sys,struct,re
d=open(sys.argv[1],'rb').read(); rx=re.compile(sys.argv[2]); _,ns,_,_,_,oh,_=struct.unpack_from('<HHIIIHH',d,0)
for k in range(ns):
    o=20+oh+40*k
    if d[o:o+8]==b'.debug$T': sz,rp=struct.unpack_from('<II',d,o+16); T=d[rp:rp+sz]
R=[];p=4
while p<len(T): l=struct.unpack_from('<H',T,p)[0]; R.append(T[p+2:p+2+l]); p+=2+l
rec=lambda i:R[i-0x1000]
def num(r,p):
    v=struct.unpack_from('<H',r,p)[0]
    if v<0x8000:return v,p+2
    return struct.unpack_from({0x8000:'<b',0x8001:'<h',0x8002:'<H',0x8003:'<i',0x8004:'<I'}[v],r,p+2)[0],p+2+{0x8000:1,0x8001:2,0x8002:2,0x8003:4,0x8004:4}[v]
def s0(r,p): e=r.index(b'\0',p); return r[p:e].decode(),e+1
def al(r,p):
    while p<len(r) and r[p]>=0xf0: p+=(r[p]&15) or 1
    return p
def args(ti):
    r=rec(ti); k=struct.unpack_from('<H',r)[0]
    if k!=0x1009: return '?'
    n,al_=struct.unpack_from('<HI',r,16); a=rec(al_); c=struct.unpack_from('<I',a,2)[0]; return '('+','.join('%x'%x for x in struct.unpack_from('<%dI'%c,a,6))+')'
for i,r in enumerate(R):
    k=struct.unpack_from('<H',r)[0]
    if k not in (0x1504,0x1505): continue
    c,prop,fl,_,vs=struct.unpack_from('<HHIII',r,2); s,p=num(r,18); n,_=s0(r,p)
    if prop&0x80 or not rx.search(n): continue
    print(n,'size',s); f=rec(fl); q=2
    while q<len(f):
        t=struct.unpack_from('<H',f,q)[0]
        if t==0x1511: # onemethod
            at,ti=struct.unpack_from('<HI',f,q+2); q+=8; intro=(at>>2)&7
            if intro in(4,6): q+=4
            nm,q=s0(f,q); print('  ',nm,args(ti),'COMPGEN' if at&0x100 else 'user')
        elif t==0x150f:
            cnt,ml=struct.unpack_from('<HI',f,q+2); nm,q=s0(f,q+8); m=rec(ml); z=2
            for _ in range(cnt):
                at,_,ti=struct.unpack_from('<HHI',m,z); z+=8
                if (at>>2)&7 in (4,6): z+=4
                print('  ',nm,args(ti),'COMPGEN' if at&0x100 else 'user')
        elif t==0x150d: _,_,=struct.unpack_from('<HI',f,q+2); _,q=num(f,q+8); nm,q=s0(f,q)
        elif t==0x1400: _,q=num(f,q+8)
        elif t in(0x1409,): q+=8
        elif t==0x150e: nm,q=s0(f,q+8)
        elif t in(0x1510,): nm,q=s0(f,q+8)
        elif t==0x1502: _,q=num(f,q+4); nm,q=s0(f,q)
        else: print('  ?',hex(t)); break
        q=al(f,q)
