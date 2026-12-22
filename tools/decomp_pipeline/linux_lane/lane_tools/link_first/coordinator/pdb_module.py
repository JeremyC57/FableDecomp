"""pdb_module.py PDB REGEX: section:offset, name and contributing object (module, library) of each public or global symbol that matches, from the DBI stream's section contributions."""
import sys,struct,pickle,re,bisect
f=sys.argv[1]; h=open(f,'rb'); b=h.read(0x400); ps,_,np,dirsz,_,dm=struct.unpack_from('<IIIIII',b,32)
def pg(n): h.seek(n*ps); return h.read(ps)
nb=(dirsz+ps-1)//ps; nm=(4*nb+ps-1)//ps
dp=struct.unpack('<%dI'%nb,b''.join(pg(x) for x in struct.unpack_from('<%dI'%nm,b,52))[:4*nb]); d=b''.join(pg(x) for x in dp)[:dirsz]
ns=struct.unpack_from('<I',d)[0]; sz=struct.unpack_from('<%dI'%ns,d,4); o=4+4*ns; st=[]
for s in sz:
    n=0 if s==0xffffffff else (s+ps-1)//ps; st.append(struct.unpack_from('<%dI'%n,d,o)); o+=4*n
rd=lambda k: b''.join(pg(x) for x in st[k])[:sz[k]]
D=rd(3)
mi,sc,sm,si=struct.unpack_from('<iiii',D,24); symrec=struct.unpack_from('<H',D,20)[0]
p=64; mods=[]
while p<64+mi:
    q=p+64; e=D.index(b'\0',q); a=D[q:e].decode('latin1'); e2=D.index(b'\0',e+1); mods.append((a,D[e+1:e2].decode('latin1'))); p=(e2+1+3)&~3
C=[]; q=64+mi; v=struct.unpack_from('<I',D,q)[0]; q+=4; rs=28 if v==0xeffe0000+19970605 else 32
for i in range((sc-4)//rs):
    s,_,of,s_,ch,m=struct.unpack_from('<HHiiIH',D,q+rs*i); C.append((s,of,s_,m))
C.sort(); K=[(c[0],c[1]) for c in C]
def mod(s,o):
    i=bisect.bisect_right(K,(s,o))-1
    return mods[C[i][3]] if i>=0 and C[i][0]==s and o<C[i][1]+C[i][2] else None
R=rd(symrec); p=0; rx=re.compile(sys.argv[2]); seen=set()
while p+4<=len(R):
    l,k=struct.unpack_from('<HH',R,p)
    if k in(0x110e,0x1009):
        if k==0x110e: _,of,s=struct.unpack_from('<IIH',R,p+4); n=R[p+14:R.index(b'\0',p+14)].decode('latin1')
        else: _,of,s=struct.unpack_from('<IIH',R,p+4); n=R[p+15:p+15+R[p+14]].decode('latin1')
        if rx.search(n): print('%d:%08x'%(s,of),n[:120],mod(s,of))
    p+=l+2
