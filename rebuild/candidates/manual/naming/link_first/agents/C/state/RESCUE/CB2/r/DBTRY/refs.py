import sys,struct,re
def load(p):
    d=open(p,'rb').read(); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0':
            q=stb+struct.unpack_from('<I',d,o+4)[0]; return d[q:d.index(b'\0',q)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    F={}; i=0
    while i<ns:
        s=nm(st+18*i); v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
        if cl in(2,3) and sec>0 and s[0] in '?_' and struct.unpack_from('<I',d,20+40*(sec-1)+36)[0]&0x20:
            h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32); F[s]=(sz,[(struct.unpack_from('<I',d,rr+10*j)[0],nm(st+18*struct.unpack_from('<I',d,rr+10*j+4)[0])) for j in range(nr)])
        i+=1+aux
    return F
a,b=load(sys.argv[1]),load(sys.argv[2]); rx=sys.argv[3]
f=[s for s in a if re.search(rx,s)][0]; x,y=a[f][1],b[f][1]
print(f[:60],len(x),len(y)); [print('  ',p,q) for p,q in zip(x,y) if p!=q and not(p[1][:1]=='$' or p[1][:2]=='__r')]
print('functions only in the unit',len(set(b)-set(a)),'only at HEAD',[s[:90] for s in set(a)-set(b)])
