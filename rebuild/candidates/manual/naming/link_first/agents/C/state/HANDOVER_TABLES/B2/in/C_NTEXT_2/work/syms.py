"""syms.py REGEX OBJ..: defined symbols that fit"""
import sys,struct,re
for f in sys.argv[2:]:
    b=open(f,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if s>0 and re.search(sys.argv[1],nm): print(f[-12:],s,c,nm[:120])
        i+=1+a
