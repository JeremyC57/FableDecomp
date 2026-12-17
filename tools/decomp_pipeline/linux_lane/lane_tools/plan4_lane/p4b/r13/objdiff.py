# objdiff.py A.obj B.obj : every external function/data symbol defined in a section; print those whose section (bytes, relocs, size) differ or are missing
import sys, struct, hashlib
def load(path):
    d=open(path,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18
    def nm(o):
        r=d[o:o+8]
        if r[:4]==b'\0\0\0\0':
            off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); return d[strt+off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+k*40) for k in range(nsec)]
    syms={}; defs={}; i=0
    while i<nsym:
        o=symp+i*18; name=nm(o); val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8); syms[i]=name
        if cls==2 and sec>0: defs[name]=(sec,val)
        i+=1+naux
    out={}
    for n,(sec,val) in defs.items():
        s=secs[sec-1]; size,ptr,rel,nrel=s[3],s[4],s[5],s[7]; raw=d[ptr:ptr+size] if ptr else b''
        rels=[struct.unpack_from('<IIH',d,rel+10*k) for k in range(nrel)]
        out[n]=(size,val,hashlib.sha1(raw).hexdigest(),tuple((va,ty,syms.get(si,'?')) for va,si,ty in rels))
    return out
a,b=load(sys.argv[1]),load(sys.argv[2]); n=0
for k in sorted(set(a)|set(b)):
    if a.get(k)!=b.get(k): n+=1; print('DIFF' if k in a and k in b else ('ONLY_A' if k in a else 'ONLY_B'), k[:160])
print('ndiff',n,'of',len(set(a)|set(b)))
