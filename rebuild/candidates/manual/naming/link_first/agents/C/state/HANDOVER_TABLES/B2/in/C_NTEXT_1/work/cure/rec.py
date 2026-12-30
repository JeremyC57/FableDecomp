"""rec.py PDB CLASS..: class records of a PDB (TPI stream), with cv.py's printer"""
import struct,mmap,sys,re
src=open('SCRATCH/lanes/CB3/nh3/cv.py').read()
f=open('SCRATCH/pdb/debug tlc/%s.pdb'%sys.argv[1],'rb'); m=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ); want=sys.argv[2:]
bs=struct.unpack_from('<I',m,32)[0]; dsz,_,bm=struct.unpack_from('<3I',m,44); n=(dsz+bs-1)//bs; k=(n*4+bs-1)//bs; maps=struct.unpack_from('<%dI'%k,m,52); pg=lambda q:m[q*bs:q*bs+bs]
mb=b''.join(map(pg,maps)); d=b''.join(map(pg,struct.unpack_from('<%dI'%n,mb,0)))[:dsz]; ns=struct.unpack_from('<I',d,0)[0]; sz=struct.unpack_from('<%dI'%ns,d,4); o=4+4*ns
for i in range(3):
    c=(sz[i]+bs-1)//bs if sz[i]!=0xffffffff else 0; q=struct.unpack_from('<%dI'%c,d,o); o+=4*c
    if i==2: t=b''.join(map(pg,q))[:sz[i]]
hs,lo,hi=struct.unpack_from('<III',t,4); R={}; p=hs
for ti in range(lo,hi): ln,l=struct.unpack_from('<HH',t,p); R[ti]=(l,t[p+4:p+2+ln]); p+=2+ln
a=src.index('def num('); b=src.index('def parse('); exec(src[a:b])
for ti,(l,d) in list(R.items()):
    if l not in(0x1504,0x1505): continue
    c,pr,fl,de,vs=struct.unpack_from('<HHIII',d,0); s,j=num(d,16); nm,_=zs(d,j)
    if nm not in want or pr&0x80: continue
    print('==',sys.argv[1],nm,hex(ti),'size',s); todo=[fl]
    while todo:
        f=R[todo.pop(0)][1]; j=0
        while j+2<=len(f):
            if f[j]>=0xf0: j+=1; continue
            k,a=struct.unpack_from('<HH',f,j)
            if k==0x1511:
                x=struct.unpack_from('<I',f,j+4)[0]; q=j+8; oo=''
                if (a>>2)&7 in(4,6): oo=' slot+%d'%struct.unpack_from('<I',f,q)[0]; q+=4
                s,j=zs(f,q); print('  ',at(a)+oo,s,ty(R,x))
            elif k==0x150f:   # overloaded: count, list, name
                c,ml=struct.unpack_from('<HI',f,j+2); s,j=zs(f,j+8); mm=R[ml][1]; q=0
                while q+8<=len(mm):
                    a2,_,x=struct.unpack_from('<HHI',mm,q); q+=8
                    if (a2>>2)&7 in(4,6): q+=4
                    print('  ',at(a2),s,ty(R,x))
            elif k==0x150d: x=struct.unpack_from('<I',f,j+4)[0]; v,q=num(f,j+8); s,j=zs(f,q); print('  ',at(a),'member',s,ty(R,x),'+%d'%v)
            elif k==0x150e: x=struct.unpack_from('<I',f,j+4)[0]; s,j=zs(f,j+8); print('  ',at(a),'static',s,ty(R,x))
            elif k==0x1400: x=struct.unpack_from('<I',f,j+4)[0]; v,j=num(f,j+8); print('  base',ty(R,x),v,a)
            elif k==0x1409: j+=8
            elif k==0x1510: x=struct.unpack_from('<I',f,j+4)[0]; s,j=zs(f,j+8); print('   nested',s,ty(R,x))
            elif k==0x1404: todo.append(struct.unpack_from('<I',f,j+4)[0]); j+=8
            else: print('leaf',hex(k)); break
