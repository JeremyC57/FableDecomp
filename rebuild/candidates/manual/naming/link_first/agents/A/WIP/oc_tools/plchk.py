import re,struct,sys,collections
b=open('t.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]; va,rs,rp=struct.unpack_from('<III',b,so+12)
f=sorted((int(m[2],16)-0x400000-va,m[1]) for m in re.finditer(r'^\s*0001:[0-9a-f]{8}\s+_(f[st]\d+|g\d|entry)\s+([0-9a-f]{8})',open('t.map').read(),re.M))
al={}; sz={}
for u in ('u0.obj','u1.obj'):
    o=open(u,'rb').read(); _,ns,_,ps,n,_,_=struct.unpack_from('<HHIIIHH',o,0); st=ps+18*n; i=0
    while i<n:
        q=ps+18*i; v,sc,t,c,a=struct.unpack_from('<IhHBB',o,q+8); nm=(o[st+struct.unpack_from('<I',o,q+4)[0]:].split(b'\0',1)[0] if o[q:q+4]==b'\0'*4 else o[q:q+8].rstrip(b'\0')).decode()
        if c==2 and sc>0 and t==0x20: h=struct.unpack_from('<8sIIIIIIHHI',o,20+40*(sc-1)); al[nm[1:]]=1<<((h[9]>>20&15)-1); sz[nm[1:]]=h[3]
        i+=1+a
c=collections.Counter(); p=0
for a,n in f:
    g=b[rp+p:rp+a]; c[al[n],'on 16' if a%16==0 else 'not on 16','filler' if g else 'no filler',set(g)<={0xCC,0x90}]+=1; p=a+sz[n]
for k,v in sorted(c.items(),key=str): print(k,v)
