import struct,sys,re
from tpi import numleaf,cstr
def load(path):
    d=open(path,"rb").read(); hs=struct.unpack_from("<I",d,4)[0]; ti=struct.unpack_from("<I",d,8)[0]; o=hs; rec={}
    while o<len(d)-4:
        ln,k=struct.unpack_from("<HH",d,o); rec[ti]=(k,d[o+4:o+2+ln]); o+=ln+2; ti+=1
    return rec
def pad(b,o):
    while o<len(b) and b[o]>=0xf0: o+=b[o]&0xf
    return o
rec=load(sys.argv[1]); pat=re.compile(sys.argv[2])
for ti,(k,b) in rec.items():
    if k not in (0x1504,0x1505): continue
    cnt,prop,fl=struct.unpack_from("<HHI",b,0)
    if prop&0x80: continue
    sz,p=numleaf(b,16); nm,p=cstr(b,p)
    if not pat.search(nm): continue
    fk,fb=rec[fl]; o=0; out=[]
    while o<len(fb):
        lk=struct.unpack_from("<H",fb,o)[0]
        if lk==0x1511:
            attr,t=struct.unpack_from("<HI",fb,o+2); q=o+8
            if ((attr>>2)&7) in (4,6): q+=4
            n,q=cstr(fb,q)
            if n in ("operator=",) or n.startswith("~"): out.append((n,"onemethod attr=%x compgen=%d"%(attr,(attr>>8)&1)))
            o=pad(fb,q); continue
        if lk==0x150f:
            c,ml=struct.unpack_from("<HI",fb,o+2); n,q=cstr(fb,o+8)
            if n in ("operator=",) or n.startswith("~"):
                mk,mb=rec[ml]; a=struct.unpack_from("<H",mb,0)[0]; out.append((n,"methodlist attr=%x compgen=%d"%(a,(a>>8)&1)))
            o=pad(fb,q); continue
        if lk==0x1400:   # BCLASS
            q=o+8; _,q=numleaf(fb,q); o=pad(fb,q); continue
        if lk==0x1409:   # VFUNCTAB
            o=pad(fb,o+8); continue
        if lk==0x150d:   # MEMBER
            q=o+8; _,q=numleaf(fb,q); _,q=cstr(fb,q); o=pad(fb,q); continue
        if lk==0x1510:   # NESTTYPE
            _,q=cstr(fb,o+8); o=pad(fb,q); continue
        if lk==0x150e:   # STMEMBER
            _,q=cstr(fb,o+8); o=pad(fb,q); continue
        out.append(("?","unparsed leaf %x"%lk)); break
    print(hex(ti),nm,out)
