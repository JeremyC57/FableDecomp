#!/usr/bin/env python3
"""objnorm.py DIR: DIR/ROW.base.obj v DIR/ROW.new.obj: like objcmp.py, but the number in an anonymous namespace's name (?A0x........, a hash of the file's path) is left out,
.sxdata is compared by the names of the handlers its symbol numbers mean, and the lists of external symbols are compared too"""
import os,re,struct,sys,glob
src=open(os.environ['S']+'/research/objcmp.py').read().split('a,b=rd(')[0]; exec(src)
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def syms(p):
    d=open(p,'rb').read(); m,n,ts,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*ns; Y={}; i=0; E=set()
    while i<ns:
        b,v,sc,ty,cl,na=struct.unpack_from('<8sIhHBB',d,ps+18*i); s=b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1'); Y[i]=N(s)
        if cl==2: E.add((N(s),sc>0))
        i+=1+na
    return Y,E
def norm(p):
    Y,E=syms(p); o={}
    for (a,s),v in rd(p).items():
        w=[]
        for by,rel,c in v:
            if s=='.sxdata': by=tuple(sorted(Y[x] for x in struct.unpack('<%dI'%(len(by)//4),by)))
            w.append((by,[(x,t,N(y)) for x,t,y in rel],c))
        o.setdefault((N(a),s),[]).extend(w)
    return o,E
D=sys.argv[1]; ok=0; bad=0
for p in sorted(glob.glob(D+'/*.base.obj')):
    q=p.replace('.base.','.new.')
    if not os.path.exists(q): print(os.path.basename(p)[:8],'NO NEW OBJECT'); bad+=1; continue
    (a,x),(b,y)=norm(p),norm(q)
    if a==b and x==y: ok+=1; continue
    bad+=1; print(os.path.basename(p)[:8],[k for k in set(a)|set(b) if a.get(k)!=b.get(k)],'SYM -',sorted(z[0] for z in x-y),'+',sorted(z[0] for z in y-x))
print('objects',ok+bad,'equal',ok,'differ',bad)
