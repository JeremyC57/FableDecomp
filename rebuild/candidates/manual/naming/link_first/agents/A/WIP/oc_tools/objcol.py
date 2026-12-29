import sys,csv,struct,os
S=os.environ['S'];K=sys.argv[1]
def coff(p):
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; ps,n=struct.unpack_from('<II',d,8); st=ps+18*n
    nm=lambda b: d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode() if b[:4]==b'\0'*4 else b.rstrip(b'\0').decode()
    secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+40*i) for i in range(ns)]
    syms=[];i=0;sel={}
    while i<n:
        b=d[ps+18*i:ps+18*i+18]; v,sc,ty,cl,na=struct.unpack('<IhHBB',b[8:])
        if cl==3 and na and v==0 and sc>0: sel[sc]=d[ps+18*(i+1)+14]
        syms.append((i,nm(b[:8]),v,sc,ty,cl)); i+=1+na
    return d,secs,syms,sel
self={}
for r in csv.DictReader(open(K+'/SELF_SYMBOLS.tsv'),delimiter='\t'):
    v=list(r.values()); 
    for c in v:
        if c and len(c)==8 and all(x in '0123456789abcdef' for x in c): self[c]=[x for x in v if x and x.startswith('?')][:1]
for r in csv.DictReader(open(K+'/NEW_ROWS.tsv'),delimiter='\t'):
    a=r['address']; b=bytes.fromhex(r['bytes'].replace(' ','')); d,secs,syms,sel=coff(S+'/oc/%s.obj'%a); byi={s[0]:s for s in syms}
    want=(self.get(a) or [None])[0]; hit=[s for s in syms if s[1]==want and s[3]>0]
    if not hit: print(a,'NO SYMBOL',want); continue
    s=hit[0]; sec=secs[s[3]-1]; code=bytearray(d[sec[4]+s[2]:sec[4]+sec[3]]); m=set(); rel=[]
    for i in range(sec[7]):
        off,si,ty=struct.unpack_from('<IIH',d,sec[5]+10*i)
        if off>=s[2]: m|=set(range(off-s[2],off-s[2]+4)); rel.append(byi[si][1])
    same=len(code)>=len(b) and all(k in m or code[k]==b[k] for k in range(len(b)))
    print(a,'obj==column',same,'size',len(code),len(b),'COMDAT' if sec[9]&0x1000 else '-','selection',sel.get(s[3]),want[:70]); print('      ',[x[:80] for x in rel])
