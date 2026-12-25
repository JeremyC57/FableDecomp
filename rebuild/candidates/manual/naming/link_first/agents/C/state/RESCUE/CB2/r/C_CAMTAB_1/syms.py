import struct,sys
d=open(sys.argv[1],'rb').read(); p,c=struct.unpack('<II',d[8:16]); st=p+18*c; i=0
while i<c:
    e=d[p+18*i:p+18*i+18]; nm=e[:8]; nm=d[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0')[0] if e[:4]==b'\0'*4 else nm.rstrip(b'\0'); v,sec,ty,cl,ax=struct.unpack('<IhHBB',e[8:18])
    if nm[:1]==b'?' : print(i,nm.decode()[:120],'val',v,'sec',sec,'cl',cl)
    i+=1+ax
