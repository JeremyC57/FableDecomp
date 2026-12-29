import struct,os,sys,collections,hashlib
from multiprocessing import Pool
R=sys.argv[1]
def one(p):
    d=open(p,'rb').read()
    if len(d)<20: return p,None
    ns=struct.unpack_from('<H',d,2)[0]; ps,n=struct.unpack_from('<II',d,8); st=ps+18*n; sel={}; out=[]; i=0
    while i<n:
        o=ps+18*i; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',d,o+8)
        if cl==3 and na and v==0 and sc>0 and sc not in sel: sel[sc]=d[o+18+14]
        elif cl==2 and sc>0:
            b=d[o:o+8]
            if b[:4]==b'\0'*4: q=st+struct.unpack('<I',b[4:])[0]; nm=d[q:d.index(b'\0',q)].decode('latin1')
            else: nm=b.rstrip(b'\0').decode('latin1')
            out.append((nm,sc,v))
        i+=1+na
    r=[]
    for nm,sc,v in out:
        h=20+40*(sc-1); sz,ptr,rp,_,nr=struct.unpack_from('<IIIIH',d,h+16)[:5]; ch=struct.unpack_from('<I',d,h+36)[0]
        s=sel.get(sc,0) if ch&0x1000 else 0
        if ch&0x20: 
            b=bytearray(d[ptr:ptr+sz])
            for k in range(nr):
                ro=struct.unpack_from('<I',d,rp+10*k)[0]; b[ro:ro+4]=b'\0\0\0\0'
            hs=hashlib.md5(bytes(b[v:]) if s==0 else bytes(b)).hexdigest()[:8]
        else: hs='data'
        r.append((nm,s,hs))
    return p,r
if __name__=='__main__':
    P=[os.path.join(x,f) for x,_,F in os.walk(R) for f in F if f.endswith('.obj')]; D=collections.defaultdict(list); bad=0
    with Pool(4) as pool:
        for p,r in pool.imap_unordered(one,P,200):
            if r is None: bad+=1; continue
            a=os.path.basename(p)[:-4][-8:]
            for nm,s,h in r: D[nm].append((a,s,h))
    X={n:v for n,v in D.items() if len(v)>1 and any(s in (0,1) for _,s,_ in v)}
    with open(sys.argv[2],'w') as f:
        f.write('name\tobjects\tstrong_in\tpickany_in\tkind\tsame_bytes\n')
        for n,v in sorted(X.items()):
            f.write('\t'.join([n,str(len(v)),','.join(sorted(a for a,s,_ in v if s in(0,1))),','.join(sorted(a for a,s,_ in v if s not in(0,1))),'data' if v[0][2]=='data' else 'code','yes' if len({h for _,_,h in v})==1 else 'no'])+'\n')
    print('objects',len(P),'bad',bad,'names',len(D),'names defined more than once with a strong one',len(X)); print(collections.Counter(('two or more strong' if sum(s in(0,1) for _,s,_ in v)>1 else 'one strong + pick-any','data' if v[0][2]=='data' else 'code') for v in X.values()))
