"""symsof.py OBJ PART: undefined/external symbols of OBJ whose name holds PART"""
import sys,struct
b=open(sys.argv[1],'rb').read(); m,n,t,ps,ns=struct.unpack_from('<HHIII',b); st=ps+18*ns; i=0
while i<ns:
    e=b[ps+18*i:ps+18*i+18]; nm=e[:8]
    s=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0]
    if sys.argv[2].encode() in s: print(struct.unpack_from('<h',e,12)[0],s.decode())
    i+=1+e[17]
