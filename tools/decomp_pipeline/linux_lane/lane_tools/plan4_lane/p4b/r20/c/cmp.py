# cmp.py : per row, the COMDAT functions whose bytes/relocs differ between head/ and new/ objects, plus symbols only on one side
import struct, sys, os
def load(p):
    d=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18
    secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+i*40) for i in range(nsec)]
    names=[]; i=0; out={}
    def nm(o):
        r=d[o:o+8]
        if r[:4]==b'\0\0\0\0':
            off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); return d[strt+off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    syms=[]
    while i<nsym:
        o=symp+i*18; n=nm(o); val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8); syms.append(n)
        for _ in range(naux): syms.append(None)
        i+=1+naux
    i=0
    while i<nsym:
        o=symp+i*18; n=syms[i]; val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
        if sec>0 and cls==2 and (typ&0x20) and val==0:
            s=secs[sec-1]; raw=d[s[4]:s[4]+s[3]] if s[4] else b''
            rel=[]
            for k in range(s[7]):
                va,si,t=struct.unpack_from('<IIH',d,s[5]+k*10); rel.append((va,syms[si],t))
            out[n]=(raw,tuple(rel))
        i+=1+naux
    return out
D=sys.argv[1] if len(sys.argv)>1 else '.'
for a in [l.strip() for l in open(D+'/rows.txt') if l.strip()]:
    h=D+'/head/%s.obj'%a; n=D+'/new/%s.obj'%a
    if not (os.path.exists(h) and os.path.exists(n)): print(a,'MISSING',os.path.exists(h),os.path.exists(n)); continue
    H=load(h); N=load(n)
    diff=[s for s in H if s in N and H[s]!=N[s]]; only_h=[s for s in H if s not in N]; only_n=[s for s in N if s not in H]
    print(a,'diff=%d'%len(diff),' '.join(diff)[:300],'| -',' '.join(only_h)[:200],'| +',' '.join(only_n)[:200])
