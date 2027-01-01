"""pdb_einit.py PDB OBJECT REGEX : functions of one object whose name matches, from its symbol stream, with the alignment of the section contribution that begins at each"""
import sys,struct,re
f=sys.argv[1]; h=open(f,'rb'); b=h.read(0x400); ps,_,np,dirsz,_,dm=struct.unpack_from('<IIIIII',b,32)
def pg(n): h.seek(n*ps); return h.read(ps)
nb=(dirsz+ps-1)//ps; nm=(4*nb+ps-1)//ps; h.seek(52); mp=struct.unpack('<%dI'%nm,h.read(4*nm))
dp=struct.unpack('<%dI'%nb,b''.join(pg(x) for x in mp)[:4*nb]); d=b''.join(pg(x) for x in dp)[:dirsz]
ns=struct.unpack_from('<I',d)[0]; sz=struct.unpack_from('<%dI'%ns,d,4); o=4+4*ns; st=[]
for s in sz:
    n=0 if s==0xffffffff else (s+ps-1)//ps; st.append(struct.unpack_from('<%dI'%n,d,o)); o+=4*n
rd=lambda k: b''.join(pg(x) for x in st[k])[:sz[k]]
D=rd(3); mi,sc=struct.unpack_from('<ii',D,24); p=64; M=[]
while p<64+mi:
    sn,cb=struct.unpack_from('<HI',D,p+34); q=p+64; e=D.index(b'\0',q); a=D[q:e].decode('latin1'); e2=D.index(b'\0',e+1); M.append((a,sn,cb)); p=(e2+1+3)&~3
q=64+mi; w=28 if struct.unpack_from('<I',D,q)[0]==0xeffe0000+19970605 else 32; con={}
for i in range((sc-4)//w):
    s,_,of,z,ch=struct.unpack_from('<HHiiI',D,q+4+w*i); con[s,of]=(1<<((ch>>20&15)-1) if ch>>20&15 else 16,z)
rx=re.compile(sys.argv[3])
for a,sn,cb in M:
    if sys.argv[2].lower() not in a.lower() or sn==0xffff: continue
    X=rd(sn); p=4
    while p+4<=min(cb,len(X)):
        l,k=struct.unpack_from('<HH',X,p)
        if k in (0x110f,0x1110,0x100a,0x100b):
            ln=struct.unpack_from('<I',X,p+16)[0]; of,s=struct.unpack_from('<IH',X,p+32); n=X[p+39:]; n=(n[:n.index(b'\0')] if k>=0x1100 else n[1:1+n[0]]).decode('latin1')
            if rx.search(n): print(a.split('\\')[-1],n,'%04x:%08x'%(s,of),'length',ln,'align',con.get((s,of),('no contribution begins here',))[0],sep='\t')
        p+=l+2
