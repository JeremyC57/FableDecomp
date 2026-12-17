# comdat.py OBJ SYMBOL : print the section bytes (hex) and relocations of SYMBOL's COMDAT
import sys,struct
d=open(sys.argv[1],'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18
def nm(o):
    r=d[o:o+8]
    if r[:4]==b'\0\0\0\0':
        off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); return d[strt+off:e].decode('latin1')
    return r.rstrip(b'\0').decode('latin1')
i=0
while i<nsym:
    o=symp+i*18; n=nm(o); val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
    if n==sys.argv[2] and sec>0:
        s=struct.unpack_from('<8sIIIIIIHHI',d,20+opt+(sec-1)*40); print(d[s[4]:s[4]+s[3]].hex(), 'nrel', s[7])
    i+=1+naux
