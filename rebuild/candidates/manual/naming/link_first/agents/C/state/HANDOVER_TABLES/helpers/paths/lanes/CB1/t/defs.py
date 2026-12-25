# defs.py OBJ: functions the object defines (name, section size, selection)
import struct,sys
d=open(sys.argv[1],'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; p,c=struct.unpack_from('<II',d,8); st=d[p+18*c:]; i=0
while i<c:
    e=d[p+18*i:p+18*i+18]; n=(st[struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0] if e[:4]==b'\0'*4 else e[:8].rstrip(b'\0')).decode('latin1'); v,s,t,cl,ax=struct.unpack_from('<IhHBB',e,8); i+=1+ax
    if s>0 and t==0x20: print(struct.unpack_from('<I',d,20+40*(s-1)+16)[0],n)
