import struct
def allf(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; d={}
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and ty==0x20 and c==2: q=struct.unpack_from('<II',b,20+oh+40*(s-1)+16); d[nm.decode('latin1')]=(q[0],b[q[1]:q[1]+q[0]])
        i+=1+a
    return d
