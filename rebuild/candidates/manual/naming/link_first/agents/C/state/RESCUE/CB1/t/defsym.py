"""defsym.py OBJ SUBSTRING...: functions that the object defines with their COMDAT selection (1 strong, 2 pick-any, - no comdat)"""
import struct,sys
p=sys.argv[1]; d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; so,n=struct.unpack_from('<II',d,8); st=so+18*n; i=0; sel={}
while i<n:
    e=so+18*i; nm=d[e:e+8]; s=(d[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0')[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0')).decode('latin-1'); v,sec,ty,sc,ax=struct.unpack_from('<IhHBB',d,e+8)
    if sec>0 and sc==3 and ax and v==0 and sec not in sel: sel[sec]=d[e+18+14]
    if sec>0 and sc==2 and any(x in s for x in sys.argv[2:]): print(p.split('/')[-1],s[:120],sel.get(sec,'-') or '-')
    i+=1+ax
