import struct
class Obj:
    def __init__(s,path):
        d=s.d=open(path,'rb').read()
        _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0)
        strt=symp+nsym*18
        def nm(o):
            r=d[o:o+8]
            if r[:4]==b'\0\0\0\0':
                off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); return d[strt+off:e].decode('latin1')
            return r.rstrip(b'\0').decode('latin1')
        s.secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+k*40) for k in range(nsec)]
        s.syms={}; s.sel={}; s.defs={}; s.undef=set(); s.bysec={}
        i=0
        while i<nsym:
            o=symp+i*18; name=nm(o); val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
            s.syms[i]=(name,val,sec,typ,cls)
            if cls==3 and naux and val==0 and sec>0 and name.startswith('.'):
                s.sel.setdefault(sec,struct.unpack_from('<B',d,o+18+14)[0])
            if cls==2 and sec>0: s.defs[name]=(sec,val,typ); s.bysec.setdefault(sec,[]).append((val,name))
            elif cls==3 and sec>0 and (typ>>4)==2: s.bysec.setdefault(sec,[]).append((val,name)); s.defs.setdefault(name,(sec,val,typ))
            elif cls==2 and sec==0 and val==0: s.undef.add(name)
            i+=1+naux
    def func(s,name):
        """-> (sel, bytes, [(off,type,target)]) ; sel 0 = non-COMDAT strong"""
        if name not in s.defs: return None
        sec,val,typ=s.defs[name]; S=s.secs[sec-1]; size,ptr,rel,nrel,ch=S[3],S[4],S[5],S[7],S[9]
        comdat=bool(ch&0x1000); sel=s.sel.get(sec,0) if comdat else 0
        end=size
        for v,n in sorted(s.bysec.get(sec,[])):
            if v>val: end=v; break
        raw=s.d[ptr+val:ptr+end]
        rels=[]
        for k in range(nrel):
            va,si,ty=struct.unpack_from('<IIH',s.d,rel+10*k)
            if val<=va<end: rels.append((va-val,ty,s.syms.get(si,('?',))[0]))
        return sel,raw,rels
    def refs(s):
        """undefined externals referenced + which section-owner references them"""
        return s.undef
def mask(b,rels):
    r=bytearray(b)
    for o,ty,_ in rels:
        for i in range(o,min(o+4,len(r))): r[i]=0
    return bytes(r)
class Exe:
    def __init__(s,path):
        d=s.d=open(path,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]
        nsec=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
        s.base=struct.unpack_from('<I',d,pe+24+28)[0]; s.secs=[]
        for k in range(nsec):
            nm,vs,va,sz,praw=struct.unpack_from('<8sIIII',d,pe+24+opt+40*k); s.secs.append((va,vs,praw,sz))
    def read(s,va,n):
        rva=va-s.base
        for a,vs,praw,sz in s.secs:
            if a<=rva<a+max(vs,sz): return s.d[praw+rva-a:praw+rva-a+n]
        return b''
