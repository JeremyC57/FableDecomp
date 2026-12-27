"""osy.py OBJ PATTERN: external symbols whose name matches, with section number and section size"""
import sys,struct,re
d=open(sys.argv[1],'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; p,c=struct.unpack_from('<II',d,8); st=d[p+18*c:]; i=0
while i<c:
    e=d[p+18*i:p+18*i+18]; n=e[:8]; n=(st[struct.unpack('<I',n[4:])[0]:].split(b'\0')[0] if n[:4]==b'\0\0\0\0' else n.rstrip(b'\0')).decode()
    v,s,t,cl,na=struct.unpack_from('<IhHBB',e,8)
    if cl==2 and re.search(sys.argv[2],n): print(s,struct.unpack_from('<I',d,20+40*(s-1)+16)[0] if s>0 else '-',n[:int(sys.argv[3]) if len(sys.argv)>3 else 170])
    i+=1+na
