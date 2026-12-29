import struct,sys
b=open(sys.argv[1],'rb').read(); n,ps,ns=struct.unpack_from('<H',b,2)[0],*struct.unpack_from('<II',b,8); st=ps+18*ns
def nm(q): return (b[st+struct.unpack_from('<I',b,q+4)[0]:].split(b'\0',1)[0] if b[q:q+4]==b'\0'*4 else b[q:q+8].rstrip(b'\0')).decode()
e=open(sys.argv[2],'rb').read(); pe=struct.unpack_from('<I',e,60)[0]; so=pe+24+struct.unpack_from('<H',e,pe+20)[0]; va,rs,rp=struct.unpack_from('<III',e,so+12)
sec={};i=0
while i<ns:
    q=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,q+8)
    if s>0 and c==2 and t==0x20: sec[s]=nm(q)
    i+=1+a
A=0x70b800
for s in sorted(sec):
    h=20+40*(s-1); sz,p,rl=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
    d=bytearray(b[p:p+sz]); r=bytearray(e[A-0x400000-va+rp:][:sz])
    for k in range(nr):
        o=struct.unpack_from('<I',b,rl+10*k)[0]; d[o:o+4]=r[o:o+4]=b'\0'*4
    ok=d==r; print('%3d %08x %4d %s %s'%(s,A if ok else 0,sz,'EQUAL' if ok else '-',sec[s][:120]))
    if ok: A=(A+sz+15)&~15
