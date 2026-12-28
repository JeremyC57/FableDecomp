# fwlocals.py NAME.. : parameters and locals (S_BPREL32) of functions of FableWin.pdb, in the order of the records
import struct,sys,mmap
f=open('/tmp/claude-0/s/912842151751/scratchpad/pdb/debug tlc/FableWin.pdb','rb'); d=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)
print(d[:32]) if len(sys.argv)<2 else None
ps,fpm,np,ds,_,mp=struct.unpack_from('<6I',d,32); g=lambda n:(n+ps-1)//ps
dirpg=struct.unpack_from('<%dI'%g(ds),d,mp*ps); D=b''.join(d[p*ps:(p+1)*ps] for p in dirpg)[:ds]
n=struct.unpack_from('<I',D,0)[0]; sz=struct.unpack_from('<%dI'%n,D,4); o=4+4*n; pg=[]
for s in sz:
    k=0 if s==0xffffffff else g(s); pg.append(struct.unpack_from('<%dI'%k,D,o)); o+=4*k
W=[x.encode() for x in sys.argv[1:]]
for i in range(n):
    if sz[i] in (0,0xffffffff) or i<5: continue
    b=b''.join(d[p*ps:(p+1)*ps] for p in pg[i])[:sz[i]]
    if b[:4]!=b'\4\0\0\0' or not any(w in b for w in W): continue
    p=4; on=False
    while p+4<=len(b):
        l,t=struct.unpack_from('<HH',b,p)
        if l<2 or p+2+l>len(b): break
        r=b[p+4:p+2+l]
        if t in (0x110f,0x1110,0x100a,0x100b):
            nm=r[35:]; nm=nm[:-1] if False else nm; nm=nm.split(b'\0',1)[0] if t>0x1100 else nm[1:1+nm[0]]; on=any(w in nm for w in W)
            if on: print('== stream',i,nm.decode('latin1'),hex(t))
        elif on and t in (0x110b,0x1006): q=r[8:]; print('   ebp%+d type %x %s'%(struct.unpack_from('<iI',r)+((q.split(b'\0',1)[0] if t==0x110b else q[1:1+q[0]]).decode('latin1'),)))
        elif on and t==6: on=False
        elif on and t not in (0x1105,0x1103): print('   rec',hex(t))
        elif on: print('   block/label',hex(t))
        p+=2+l
