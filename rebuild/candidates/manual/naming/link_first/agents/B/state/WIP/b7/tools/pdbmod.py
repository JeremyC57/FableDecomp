"""pdbmod.py PDB EXE VA... : object (module) that contributed each VA (DBI section contributions), and that contribution's range"""
import sys,struct
from collections import Counter
f=open(sys.argv[1],'rb'); h=f.read(56); assert h.startswith(b'Microsoft C/C++ MSF 7.00'),h[:32]
bs,_,nb,dirsz,_,mapb=struct.unpack_from('<6I',h,32)
def blk(i): f.seek(i*bs); return f.read(bs)
nd=(dirsz+bs-1)//bs; m=b''.join(blk(mapb+i) for i in range((nd*4+bs-1)//bs))
D=b''.join(blk(x) for x in struct.unpack_from('<%dI'%nd,m))[:dirsz]
n=struct.unpack_from('<I',D)[0]; sz=struct.unpack_from('<%dI'%n,D,4); p=4+4*n; bl=[]
for s in sz:
    k=0 if s==0xffffffff else (s+bs-1)//bs; bl.append(struct.unpack_from('<%dI'%k,D,p)); p+=4*k
def st(i): return b''.join(blk(b) for b in bl[i])[:sz[i]]
d=st(3); ms,cs=struct.unpack_from('<II',d,24); p=64; mods=[]
while p<64+ms:
    q=p+64; e=d.index(b'\0',q); a=d[q:e].decode('latin1'); e2=d.index(b'\0',e+1); mods.append((a,d[e+1:e2].decode('latin1'))); p=(e2+1+3)&~3
c=d[64+ms:64+ms+cs]; ver=struct.unpack_from('<I',c)[0]; step=28 if ver==0xeffe0000+19970605 else 32
C=[struct.unpack_from('<HxxIIIHxxII',c,o) for o in range(4,len(c)-27,step)]
x=open(sys.argv[2],'rb').read(); pe=struct.unpack_from('<I',x,0x3c)[0]; ns=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
base=struct.unpack_from('<I',x,pe+52)[0]; S=[struct.unpack_from('<I',x,o+40*i+12)[0] for i in range(ns)]
print('modules',len(mods),'contribs',len(C),'base',hex(base))
for a in sys.argv[3:]:
    v=int(a,16)
    for s,off,size,ch,im,_,_ in C:
        lo=base+S[s-1]+off if 0<s<=ns else -1
        if lo<=v<lo+size: print(a,'module',im,mods[im][0],'contribution %08x + %d'%(lo,size))
