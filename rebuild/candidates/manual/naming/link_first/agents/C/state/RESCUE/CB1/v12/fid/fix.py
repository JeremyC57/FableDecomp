import os,hashlib,glob,re
L=os.environ['L'];K=os.environ['KITS']+'/C_PKTABLES_1'
M='// Fidelity: scaffolding, not retail'
rows={'00c33330':('namespace {   // no retail function','namespace {   '+M),'00c34710':('namespace {','namespace {   '+M),'00c34790':('namespace {','namespace {   '+M)}
F=open(K+'/FILES.tsv',newline='').read()
for a,(o,n) in rows.items():
    p=glob.glob(K+'/stage/rebuild/src/compiled/00/c3/*_%s.cpp'%a); assert len(p)==1
    for q in p+[L+'/v12/pk1/src/%s.cpp'%a]:
        b=open(q,'rb').read()
        if q==p[0]:
            open(L+'/v12/fid/old/%s.cpp'%a,'wb').write(b); h0=hashlib.sha1(b).hexdigest()
        r=re.compile(rb'(?m)^'+re.escape(o.encode())+rb'(?=\r?$)'); assert len(r.findall(b))==1,(q)
        c=r.sub(n.encode(),b)
        open(q,'wb').write(c)
        if q==p[0]:
            open(L+'/v12/fid/src/%s.cpp'%a,'wb').write(c); h1=hashlib.sha1(c).hexdigest()
    assert F.count(h0)==1; F=F.replace(h0,h1); print(a,h0[:8],h1[:8])
open(K+'/FILES.tsv','w',newline='').write(F)
P=L+'/k/C_PKTABLES_1.patch'; s=open(P,encoding='latin1',newline='').read(); parts=re.split(r'(?m)^(?=diff --git |--- a/)',s) 
parts=re.split(r'(?m)^(?=diff --git )',s); print(len(parts)); 
for i,x in enumerate(parts):
    for a,(o,n) in rows.items():
        if '_%s.cpp'%a in x.split('\n',1)[0]:
            if '\n+'+o+'\n' in x: x=x.replace('\n+'+o+'\n','\n+'+n+'\n',1)
            else:
                assert x.count('\n '+o+'\n')==1; x=x.replace('\n '+o+'\n','\n-'+o+'\n+'+n+'\n')
            parts[i]=x; print('patch',a)
open(P,'w',encoding='latin1',newline='').write(''.join(parts))
