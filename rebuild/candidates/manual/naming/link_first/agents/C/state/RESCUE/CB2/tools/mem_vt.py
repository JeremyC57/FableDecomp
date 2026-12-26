import struct,sys,re
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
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
            vo=struct.unpack_from("<I",fb,q)[0] if ((attr>>2)&7) in (4,6) else -1; q+=4*(vo>=0)
            n,q=cstr(fb,q)
            out.append((n,"attr=%x compgen=%d vt=%x"%(attr,(attr>>8)&1,vo)))
            o=pad(fb,q); continue
        if lk==0x150f:
            c,ml=struct.unpack_from("<HI",fb,o+2); n,q=cstr(fb,o+8)
            mk,mb=rec[ml]; z=0
            while z+8<=len(mb):
                at,_,ty=struct.unpack_from("<HHI",mb,z); z+=8
                if ((at>>2)&7) in (4,6): z+=4
                out.append((n,"overload type=%x attr=%x compgen=%d"%(ty,at,(at>>8)&1)))
            o=pad(fb,q); continue
        if lk==0x1400:   # BCLASS
            q=o+8; _,q=numleaf(fb,q); o=pad(fb,q); continue
        if lk==0x1409:   # VFUNCTAB
            o=pad(fb,o+8); continue
        if lk==0x150d:   # MEMBER
            q=o+8; of,q=numleaf(fb,q); n,q=cstr(fb,q); out.append((n,'MEMBER attr=%x off=%d'%(struct.unpack_from('<H',fb,o+2)[0],of))); o=pad(fb,q); continue
        if lk==0x1510:   # NESTTYPE
            _,q=cstr(fb,o+8); o=pad(fb,q); continue
        if lk==0x150e:   # STMEMBER
            _,q=cstr(fb,o+8); o=pad(fb,q); continue
        out.append(("?","unparsed leaf %x"%lk)); break
    print(hex(ti),nm,out)
