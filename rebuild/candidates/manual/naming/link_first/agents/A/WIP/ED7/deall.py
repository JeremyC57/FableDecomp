import sys,struct,os,collections,hashlib
from multiprocessing import Pool
D,pat=sys.argv[1],sys.argv[2]
def go(f):
    b=open(D+'/'+f,'rb').read(); r=[]
    if pat.encode() not in b: return r
    so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; i=0; syms=[]
    while i<ns:
        o=so+18*i
        n=b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
        syms.append((i,n,struct.unpack_from('<h',b,o+12)[0],b[o+16])); i+=1+b[o+17]
    nsec=struct.unpack_from('<H',b,2)[0]; used=set()
    for s in range(nsec):
        h=20+40*s; rp=struct.unpack_from('<I',b,h+24)[0]; nr=struct.unpack_from('<H',b,h+32)[0]
        if b[h:h+6]==b'.debug': continue
        for k in range(nr): used.add(struct.unpack_from('<I',b,rp+10*k+4)[0])
    for i,n,s,c in syms:
        if pat in n and c in (2,3):
            if s>0:
                h=20+40*(s-1); sz,p=struct.unpack_from('<II',b,h+16); d=b[p:p+sz].hex()
            else: sz,d=-1,'extern'
            r.append((n,sz,d,i in used,f))
    return r
if __name__=='__main__':
    fs=sys.argv[3:] or sorted(os.listdir(D))
    c=collections.defaultdict(list)
    with Pool(3) as p:
        for r in p.imap_unordered(go,fs,chunksize=300):
            for n,sz,d,u,f in r: c[(n,sz,d,u)].append(f)
    for k,v in sorted(c.items()): print(k,len(v),v[:4])
