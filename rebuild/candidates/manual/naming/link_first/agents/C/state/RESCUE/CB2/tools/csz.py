# csz.py OBJ REGEX : size and calls of every defined function whose name matches
import sys,struct,re
d=open(sys.argv[1],'rb').read(); st,k=struct.unpack_from('<II',d,8); sb=st+18*k
nm=lambda o: d[sb+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0].decode() if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0').decode()
i=0
while i<k:
    o=st+18*i; v,se,t,c,a=struct.unpack_from('<IhHBB',d,o+8)
    if c==2 and se>0 and re.search(sys.argv[2],nm(o)):
        h=20+40*(se-1); sz,rp,rl=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]; print(sz,nm(o)[:120])
        if len(sys.argv)>3:
            for q in range(nr): va,sy,ty=struct.unpack_from('<IIH',d,rl+10*q); print('   %x %s'%(va,nm(st+18*sy)[:110]))
    i+=1+a
