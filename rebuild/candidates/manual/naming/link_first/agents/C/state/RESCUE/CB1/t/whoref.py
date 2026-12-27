"""whoref.py OBJ SYMBOL: every relocation in the object that names SYMBOL: section name, the section's own functions, offset"""
import sys,struct
d=open(sys.argv[1],'rb').read(); w=sys.argv[2]; _,ns,_,sp,n,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+n*18; S={}; F={}; i=0
while i<n:
    o=sp+i*18; nm=(d[st+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0] if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0')).decode('latin1'); v,sec,ty,cl,ax=struct.unpack_from('<IhHBB',d,o+8); S[i]=(nm,sec,cl)
    if sec>0 and cl==2: F.setdefault(sec,[]).append(nm)
    i+=1+ax
x=[k for k,q in S.items() if q[0]==w]; print('symbol',len(x),'defined in section',[S[k][1] for k in x]); c=0
for s in range(ns):
    q=struct.unpack_from('<8sIIIIIIHHI',d,20+opt+40*s)
    for k in range(q[7]):
        va,si,ty=struct.unpack_from('<IIH',d,q[5]+10*k)
        if si in x: c+=1; print('  section',s+1,q[0].rstrip(b'\0').decode(),'+%x'%va,'type',ty,[f[:90] for f in F.get(s+1,[])])
print('references',c)
