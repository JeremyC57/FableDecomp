# comd.py OBJ NAMEPART: the COMDAT sections whose symbol holds NAMEPART: bytes, relocations, alignment, selection
import sys,struct
d=open(sys.argv[1],'rb').read(); ns,=struct.unpack_from('<H',d,2); sp,n=struct.unpack_from('<II',d,8); so=20+struct.unpack_from('<H',d,16)[0]; st=sp+18*n
def nm(b): return d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode() if b[:4]==b'\0\0\0\0' else b.rstrip(b'\0').decode()
Y=[];i=0
while i<n:
    e=d[sp+18*i:sp+18*i+18]; Y.append((i,nm(e[:8]))+struct.unpack('<IhHBB',e[8:])+(d[sp+18*i+18:sp+18*i+36],)); k=e[17]; Y+= [None]*k; i+=1+k
sel={y[3]:y[7][14] for y in Y if y and y[6] and y[5]==3 and y[2]==0 and y[1].startswith('.')}
for y in Y:
    if y and sys.argv[2] in y[1] and y[3]>0 and y[5]==2:
        h=d[so+40*(y[3]-1):][:40]; sz,ptr,rp,_,nr,_,fl=struct.unpack('<IIIIHHI',h[16:40]); print('sec',y[3],y[1],d[ptr:ptr+sz].hex(),'align',1<<((fl>>20&15)-1),'sel',sel.get(y[3]),[(struct.unpack_from('<I',d,rp+10*q)[0],Y[struct.unpack_from('<I',d,rp+10*q+4)[0]][1]) for q in range(nr)])
    elif y and sys.argv[2] in y[1]: print('undef' if y[3]==0 else 'other',y[1])
