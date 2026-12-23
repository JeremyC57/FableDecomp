"""tpi_flags.py REGEX [PDB]: class records of an MSF PDB type stream: size, bases, members and methods; each method ends in [COMPGEN] (compiler-generated, CV field attribute bit 8) or [user].
PDB: a path, or a file name under $FABLE_PDB_DIR (default Ego_r.pdb)."""
import sys,struct,re,os
a=sys.argv[2] if len(sys.argv)>2 else 'Ego_r.pdb'; f=a if os.path.exists(a) else os.path.join(os.environ.get('FABLE_PDB_DIR','.'),a)
h=open(f,'rb')
b=h.read(0x400);ps,_,np,dirsz,_,dm=struct.unpack_from('<IIIIII',b,32)
def pg(n):h.seek(n*ps);return h.read(ps)
nb=(dirsz+ps-1)//ps
nm_=(4*nb+ps-1)//ps
dirp=struct.unpack('<%dI'%nb,b''.join(pg(x) for x in struct.unpack_from('<%dI'%nm_,b,52))[:4*nb])
d=b''.join(pg(x) for x in dirp)[:dirsz]
ns=struct.unpack_from('<I',d)[0];sz=struct.unpack_from('<%dI'%ns,d,4);o=4+4*ns
st=[]
for s in sz:
    n=0 if s==0xffffffff else (s+ps-1)//ps
    st.append(struct.unpack_from('<%dI'%n,d,o));o+=4*n
T=b''.join(pg(x) for x in st[2])[:sz[2]]
ver,hs,lo,hi,rb=struct.unpack_from('<IIIII',T)
off=[];p=hs
while p<hs+rb and len(off)<hi-lo:
    off.append(p);p+=2+struct.unpack_from('<H',T,p)[0]
def rec(i):
    p=off[i-lo];l=struct.unpack_from('<H',T,p)[0];return T[p+2:p+2+l]
def num(r,p):
    v=struct.unpack_from('<H',r,p)[0]
    if v<0x8000:return v,p+2
    k={0x8000:('<b',1),0x8001:('<h',2),0x8002:('<H',2),0x8003:('<i',4),0x8004:('<I',4)}[v];return struct.unpack_from(k[0],r,p+2)[0],p+2+k[1]
def st0(r,p):
    e=r.index(b'\0',p);return r[p:e].decode('latin1'),e+1
B={3:'void',0x10:'signed char',0x20:'uchar',0x70:'char',0x71:'wchar_t',0x11:'short',0x21:'ushort',0x72:'short',0x73:'ushort',0x12:'long',0x22:'ulong',0x74:'int',0x75:'uint',0x40:'float',0x41:'double',0x30:'bool',0:'none'}
def ty(i,dep=0):
    if i<lo:
        return B.get(i&0xff,'t%x'%i)+('*' if i&0x700 else '')
    r=rec(i);k=struct.unpack_from('<H',r)[0]
    if k==0x1001:m,=struct.unpack_from('<I',r,2);a,=struct.unpack_from('<H',r,6);return ('const ' if a&1 else '')+ty(m,dep+1)
    if k==0x1002:
        m,a=struct.unpack_from('<II',r,2);return ty(m,dep+1)+('&' if (a>>5)&7==1 else '*')
    if k in(0x1504,0x1505):return st0(r,num(r,18)[1])[0]
    if k==0x1506:return st0(r,num(r,10)[1])[0]
    if k==0x1507:return st0(r,14)[0]
    if k==0x1201:
        n,=struct.unpack_from('<I',r,2);return '('+', '.join(ty(x) for x in struct.unpack_from('<%dI'%n,r,6))+')'
    if k==0x1009:
        rt,c,t,cc,at,n,al,adj=struct.unpack_from('<IIIBBHIi',r,2);return ty(rt)+' '+ty(al)
    if k==0x1008:
        rt,cc,at,n,al=struct.unpack_from('<IBBHI',r,2);return ty(rt)+' fn'+ty(al)
    return 'x%x'%k
def fl(i):
    r=rec(i);p=2
    while p<len(r):
        if r[p]>=0xf0:p+=r[p]&15;continue
        k=struct.unpack_from('<H',r,p)[0]
        if k==0x1400:
            a,t=struct.unpack_from('<HI',r,p+2);o,p=num(r,p+8);yield 'base +%x %s'%(o,ty(t))
        elif k==0x150d:
            a,t=struct.unpack_from('<HI',r,p+2);o,p=num(r,p+8);n,p=st0(r,p);yield '+%x %s %s'%(o,ty(t),n)
        elif k==0x150f:
            c,m=struct.unpack_from('<HI',r,p+2);n,p=st0(r,p+8);R=rec(m);q=2
            while q<len(R):
                a,_,t=struct.unpack_from('<HHI',R,q);q+=8;v=''
                if (a>>2)&7 in(4,6):v='vt+%x '%struct.unpack_from('<I',R,q)[0];q+=4
                yield '%s%s %s [%s]'%(v,n,ty(t),('COMPGEN ' if a&0x100 else 'user ')+str(a&3))
        elif k==0x1511:
            a,t=struct.unpack_from('<HI',r,p+2);p+=8;v=''
            if (a>>2)&7 in(4,6):v='vt+%x '%struct.unpack_from('<I',r,p)[0];p+=4
            n,p=st0(r,p);yield '%s%s %s [%s]'%(v,n,ty(t),('COMPGEN ' if a&0x100 else 'user ')+str(a&3))
        elif k==0x1409:p+=8
        elif k==0x1510:n,p=st0(r,p+8)
        elif k==0x150e:
            a,t=struct.unpack_from('<HI',r,p+2);n,p=st0(r,p+8);yield 'static %s'%n
        elif k==0x1404:
            yield from fl(struct.unpack_from('<I',r,p+4)[0]);p+=8
        elif k==0x1502:
            v,p=num(r,p+4);n,p=st0(r,p)
        else:yield '?%x'%k;return
if __name__=='__main__':
    rx=re.compile(sys.argv[1])
    for i in range(lo,lo+len(off)):
        p=off[i-lo];k=struct.unpack_from('<H',T,p+2)[0]
        if k in(0x1504,0x1505):
            r=rec(i);n,pr,f=struct.unpack_from('<HHI',r,2);s,q=num(r,18);nm=st0(r,q)[0]
            if rx.search(nm) and not pr&0x80:
                print('== %s size %x (%x)'%(nm,s,i))
                for x in fl(f):print('   ',x)
