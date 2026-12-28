"""order.py OBJ: code COMDATs in the order of the object: size, selection, symbol"""
import struct,sys
b=open(sys.argv[1],'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; N={}; SEL={}
while i<ns:
    x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
    if c==2 and s>0: N.setdefault(s,[]).append(nm)
    if c==3 and a and s>0: SEL.setdefault(s,b[sp+18*i+18+14])
    i+=1+a
for s in range(1,n+1):
    h=b[20+oh+40*(s-1):60+oh+40*(s-1)]
    if h[:5]==b'.text': print(struct.unpack_from('<I',h,16)[0],SEL.get(s),*N.get(s,['?']))
