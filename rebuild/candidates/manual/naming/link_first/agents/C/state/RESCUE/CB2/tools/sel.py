"""sel.py OBJ REGEX.. : COMDAT selection of the function symbols that match (1 strong, 2 pick-any, - no COMDAT)"""
import sys,struct,re
d=open(sys.argv[1],'rb').read(); n=struct.unpack_from('<H',d,2)[0]; so,ns,oh=struct.unpack_from('<IIH',d,8); st=so+18*ns
nm=lambda q:q.rstrip(b'\0').decode('latin-1') if q[:4]!=b'\0\0\0\0' else (lambda o:d[o:d.index(b'\0',o)].decode('latin-1'))(st+struct.unpack_from('<I',q,4)[0])
i=0;S={};F=[]
while i<ns:
    o=so+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',d,o+8); N=nm(d[o:o+8])
    if s>0 and c==3 and v==0 and a: S[s]=d[o+18+14]
    if s>0 and c==2: F.append((N,s))
    i+=1+a
for N,s in F:
    if any(re.search(r,N) for r in sys.argv[2:]): print(S.get(s,'-'),struct.unpack_from('<I',d,20+oh+40*(s-1)+16)[0],N)
