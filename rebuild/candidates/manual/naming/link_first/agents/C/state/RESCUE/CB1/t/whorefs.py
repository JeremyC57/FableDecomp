"""whorefs.py OBJ SUBSTRING: code sections (with their public names) that refer to symbols holding SUBSTRING"""
import sys,struct
d=open(sys.argv[1],'rb').read(); _,ns,_,ps,nn,oh,_=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*nn
def nm(o):
    b=d[o:o+8]
    if b[:4]==b'\0\0\0\0': q=st+struct.unpack_from('<I',b,4)[0]; return d[q:d.index(b'\0',q)].decode()
    return b.rstrip(b'\0').decode()
S={}; i=0; byi={}
while i<nn:
    o=ps+18*i; n=nm(o); v,sec,ty,cl,ax=struct.unpack_from('<IhHBB',d,o+8); byi[i]=n
    if sec>0 and cl==2: S.setdefault(sec,[]).append(n)
    i+=1+ax
for k in range(ns):
    o=20+oh+40*k; sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',d,o+16); fl=struct.unpack_from('<I',d,o+36)[0]
    if not fl&0x20: continue
    if fl&0x01000000 and nr==0xffff: nr=struct.unpack_from('<I',d,rl)[0]
    hit={}
    for j in range(nr):
        va,si,t=struct.unpack_from('<IIH',d,rl+10*j); n=byi.get(si,'')
        if sys.argv[2] in n and n not in S.get(k+1,[]): hit[n]=hit.get(n,0)+1
    for n,c in hit.items(): print(k+1,(S.get(k+1) or ['?'])[0][:150],'->',c,n[:150])
