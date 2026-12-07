# coffeq.py <a.obj> <b.obj>: compare two COFF objects keyed by section (COMDAT symbol, else name#n), ignoring the timestamp, section order,
# alignment bits and .debug* sections; compiler-local $L/$S/$T label numbers normalised. diff(a,b) -> (changed keys, align-only keys)
import struct,re,sys
def norm(n): return re.sub(r'^\$[LST]\d+$','$X',n)
def parse(p):
    d=open(p,'rb').read()
    mach,nsec,ts,symp,nsym,opt,ch=struct.unpack_from('<HHIIIHH',d,0)
    strt=symp+nsym*18
    def nm(raw):
        if raw[:4]==b'\0\0\0\0':
            o=struct.unpack_from('<I',raw,4)[0]; e=d.index(b'\0',strt+o); return d[strt+o:e].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    syms={};order=[];i=0
    while i<nsym:
        raw=d[symp+i*18:symp+i*18+18]; n=nm(raw[:8]); val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',raw,8)
        aux=d[symp+(i+1)*18:symp+(i+1+naux)*18]; syms[i]=(n,val,sec,typ,cls,aux); order.append(i); i+=1+naux
    hdr=[]
    for k in range(nsec):
        o=20+opt+k*40; raw=d[o:o+40]; name=raw[:8].rstrip(b'\0').decode('latin1')
        if name.startswith('/'): name=nm(b'\0\0\0\0'+struct.pack('<I',int(name[1:])))
        hdr.append((name,)+struct.unpack_from('<IIIIIIHHI',raw,8))
    key={};cnt={}
    for k,(name,vs,va,sz,pd,pr,pl,nr,nl,c) in enumerate(hdr):
        sec=k+1
        if c&0x1000:
            cand=[syms[j][0] for j in order if syms[j][2]==sec and syms[j][0]!=name and not syms[j][0].startswith('$')]
            key[sec]=cand[0] if cand else f'{name}#comdat{sec}'
        else:
            cnt[name]=cnt.get(name,0)+1; key[sec]=f'{name}#{cnt[name]}'
    def sname(j):
        n,val,sec,typ,cls,aux=syms[j]
        if cls==3 and val==0 and sec>0 and n==hdr[sec-1][0]: return '[sec]'+key[sec]
        return norm(n)
    secs={}
    for k,(name,vs,va,sz,pd,pr,pl,nr,nl,c) in enumerate(hdr):
        if name.startswith('.debug'): continue
        data=d[pd:pd+sz] if pd else b''
        rel=tuple((lambda rva,si,ty:(rva,sname(si) if si in syms else si,ty))(*struct.unpack_from('<IIH',d,pr+r*10)) for r in range(nr))
        secs[key[k+1]]=(c&~0x00F00000,c&0x00F00000,data,rel)
    ext={}
    for j in order:
        n,val,sec,typ,cls,aux=syms[j]
        if cls==2: ext[n]=(key.get(sec,sec) if sec>0 else sec,val,typ)
    return secs,ext
def diff(a,b):
    sa,ea=parse(a); sb,eb=parse(b); ch=[];al=[]
    for k in sorted(set(sa)|set(sb)):
        if k not in sa: ch.append('+'+k); continue
        if k not in sb: ch.append('-'+k); continue
        x,y=sa[k],sb[k]
        if x[0]!=y[0] or x[2]!=y[2] or x[3]!=y[3]: ch.append(k)
        elif x[1]!=y[1]: al.append(k)
    for n in sorted(set(ea)|set(eb)):
        if ea.get(n)!=eb.get(n) and n not in ch: ch.append('ext:'+n)
    return ch,al
if __name__=='__main__':
    c,a=diff(sys.argv[1],sys.argv[2]); print('EQUAL' if not c else 'DIFF '+str(len(c)), 'align:'+str(len(a)))
    for x in c[:40]: print('  ',x)
    for x in a[:10]: print('  align',x)
