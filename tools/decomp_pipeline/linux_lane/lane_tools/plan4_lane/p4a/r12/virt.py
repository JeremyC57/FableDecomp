# intro.py TPI OUT : every introducing virtual (LF_ONEMETHOD / LF_METHODLIST entry with mprop 4 or 6) of every defined class in an
# extracted TPI stream: class, method, vtable offset (vbaseoff), slot = offset / 4, pure (mprop 6).
import struct, sys
sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p4a/vft1/pdb')
from tpi import numleaf, cstr
def load(path):
    d=open(path,'rb').read(); hs=struct.unpack_from('<I',d,4)[0]; ti=struct.unpack_from('<I',d,8)[0]; o=hs; rec={}
    while o<len(d)-4:
        ln,k=struct.unpack_from('<HH',d,o); rec[ti]=(k,d[o+4:o+2+ln]); o+=ln+2; ti+=1
    return rec
def pad(b,o):
    while o<len(b) and b[o]>=0xf0: o+=b[o]&0xf
    return o
def num(b,o):
    v,o2=numleaf(b,o); return o2
rec=load(sys.argv[1]); out=open(sys.argv[2],'w'); n=0
def fields(fl):
    seen=set()
    while fl and fl not in seen and fl in rec:
        seen.add(fl); k,b=rec[fl]; o=0; nxt=None
        while o<len(b):
            lk=struct.unpack_from('<H',b,o)[0]
            if lk==0x1511:
                attr,t=struct.unpack_from('<HI',b,o+2); q=o+8; mp=(attr>>2)&7; vo=None
                if mp in (4,6): vo=struct.unpack_from('<I',b,q)[0]; q+=4
                nm,q=cstr(b,q); yield ('one',nm,attr,vo); o=pad(b,q)
            elif lk==0x150f:
                c,ml=struct.unpack_from('<HI',b,o+2); nm,q=cstr(b,o+8)
                if ml in rec:
                    mk,mb=rec[ml]; p=0
                    while p+8<=len(mb):
                        a,_,t=struct.unpack_from('<HHI',mb,p); p+=8; mp=(a>>2)&7; vo=None
                        if mp in (4,6): vo=struct.unpack_from('<I',mb,p)[0]; p+=4
                        yield ('list',nm,a,vo)
                o=pad(b,q)
            elif lk==0x1400: o=pad(b,num(b,o+8))
            elif lk in (0x1401,0x1402): o=pad(b,num(b,num(b,o+12)))
            elif lk==0x150d: q=num(b,o+8); nm,q=cstr(b,q); o=pad(b,q)
            elif lk==0x150e: nm,q=cstr(b,o+8); o=pad(b,q)
            elif lk==0x1510: nm,q=cstr(b,o+8); o=pad(b,q)
            elif lk==0x1409: o=pad(b,o+8)
            elif lk==0x1502: q=num(b,o+4); nm,q=cstr(b,q); o=pad(b,q)
            elif lk==0x1404: nxt=struct.unpack_from('<I',b,o+4)[0]; o=pad(b,o+8)
            else: break
        fl=nxt
done=set()
for ti,(k,b) in rec.items():
    if k not in (0x1504,0x1505): continue
    cnt,prop,fl=struct.unpack_from('<HHI',b,0)
    if prop&0x80: continue
    sz,p=numleaf(b,16); nm,p=cstr(b,p)
    if nm in done: continue
    done.add(nm)
    for kind,m,attr,vo in fields(fl):
        mp=(attr>>2)&7
        out.write('%s\t%s\t%d\t%s\t%s\n'%(nm,m,mp,'' if vo is None else vo//4,'AAE'[0] if False else ['private','protected','public','?'][(attr&3)-1 if attr&3 else 3])); n+=1
print(n,'introducing virtuals')
