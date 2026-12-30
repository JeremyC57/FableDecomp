import sys,struct
d=open(sys.argv[1],'rb').read();bs,fp,nb,ds,u=struct.unpack_from('<IIIII',d,32);r=[]
n=-(-ds//bs);nm=-(-n*4//bs);m=struct.unpack_from('<%dI'%nm,d,52);dp=b''.join(d[x*bs:x*bs+bs] for x in m)
D=b''.join(d[x*bs:x*bs+bs] for x in struct.unpack_from('<%dI'%n,dp,0));ns=struct.unpack_from('<I',D,0)[0];sz=struct.unpack_from('<%dI'%ns,D,4);o=4+4*ns
for i,s in enumerate(sz):
    k=0 if s==0xffffffff else -(-s//bs);p=struct.unpack_from('<%dI'%k,D,o);o+=4*k
    if i==2:open(sys.argv[2],'wb').write(b''.join(d[x*bs:x*bs+bs] for x in p)[:s])
