# fncmp.py SYMBOL A.obj B.obj: is the COMDAT function SYMBOL the same (raw bytes and relocations by name) in two objects
import sys,struct
def load(p,sym):
    d=open(p,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; ps,ns=struct.unpack_from('<II',d,8); so=ps+18*ns
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0': x=so+struct.unpack_from('<I',d,o+4)[0]; return d[x:d.index(b'\0',x)].decode()
        return d[o:o+8].rstrip(b'\0').decode()
    names={}; i=0; hit=None
    while i<ns:
        o=ps+18*i; names[i]=nm(o); v,s,ty,c,a=struct.unpack_from('<IhHBB',d,o+8)
        if names[i]==sym and s>0: hit=(s,v)
        i+=1+a
    if not hit: return None
    so_=20+40*(hit[0]-1); sz,raw,rel=struct.unpack_from('<III',d,so_+16); nr=struct.unpack_from('<H',d,so_+32)[0]
    R=[]
    for k in range(nr):
        va,si,ty=struct.unpack_from('<IIH',d,rel+10*k); x=names.get(si,'?'); R.append((va,ty,'local' if x[:1] in '$_' and not x.startswith('__') else x))
    return hit[1],d[raw:raw+sz],R
a,b=(load(p,sys.argv[1]) for p in sys.argv[2:4])
print('missing' if not a or not b else ('EQUAL %d bytes %d relocations'%(len(a[1]),len(a[2])) if a==b else 'DIFFERENT %d %d'%(len(a[1]),len(b[1]))))
