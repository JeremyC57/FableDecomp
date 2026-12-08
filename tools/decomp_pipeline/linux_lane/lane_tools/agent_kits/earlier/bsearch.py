# bsearch.py <exe> <obj> <sym>...: masked (relocation fields wildcarded) byte search of each COMDAT symbol's body over the exe's code sections
import sys,struct,re
def coff(p):
    d=open(p,'rb').read(); nsec,=struct.unpack_from('<H',d,2); symp,nsym=struct.unpack_from('<II',d,8); opt,=struct.unpack_from('<H',d,16)
    secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+40*i) for i in range(nsec)]
    strt=symp+18*nsym; syms={}; i=0
    while i<nsym:
        n,val,sec,typ,cls,aux=struct.unpack_from('<8sIhHBB',d,symp+18*i)
        nm=d[strt+struct.unpack_from('<I',n,4)[0]:].split(b'\0')[0] if n[:4]==b'\0\0\0\0' else n.rstrip(b'\0')
        if sec>0 and (typ&0x20): syms[nm.decode()]=(sec,val)
        i+=1+aux
    return d,secs,syms
def body(p,sym):
    d,secs,syms=coff(p); sec,val=syms[sym]; s=secs[sec-1]; raw=bytearray(d[s[4]:s[4]+s[3]]); m=[True]*len(raw)
    for k in range(s[7]):
        off,si,t=struct.unpack_from('<IIH',d,s[5]+10*k)
        for j in range(4): m[off+j]=False
    return bytes(raw[val:]),m[val:]
def pe(p):
    d=open(p,'rb').read(); e,=struct.unpack_from('<I',d,0x3c); nsec,=struct.unpack_from('<H',d,e+6); opt,=struct.unpack_from('<H',d,e+20); ib,=struct.unpack_from('<I',d,e+24+28)
    out=[]
    for i in range(nsec):
        nm,vs,va,rs,rp,_,_,_,_,ch=struct.unpack_from('<8sIIIIIIHHI',d,e+24+opt+40*i)
        if ch&0x20: out.append((ib+va,d[rp:rp+rs]))
    return out
ex=pe(sys.argv[1])
for sym in sys.argv[3:]:
    b,m=body(sys.argv[2],sym)
    pat=b''.join(re.escape(bytes([c])) if k else b'.' for c,k in zip(b,m))
    hits=[va+x.start() for va,t in ex for x in re.finditer(pat,t,re.S)]
    print(f"{len(b)}B hits={','.join(hex(h) for h in hits) or 'none'} {sym[:90]}")
