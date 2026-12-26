"""libtypes.py LIB CLASS...: type records (.debug$T) of a library built with VC7.1: attributes of the constructors and destructor, member names with offsets. 0x100 = compgenx, 0x10-0x1c method kind, low 2 bits access."""
import os,struct,sys
b=open(sys.argv[1],'rb').read(); want=sys.argv[2:]; p=8; names=b''; got={}
def num(d,i):
    v=struct.unpack_from('<H',d,i)[0]
    if v<0x8000: return v,i+2
    f={0x8000:('<b',1),0x8001:('<h',2),0x8002:('<H',2),0x8003:('<i',4),0x8004:('<I',4)}[v]; return struct.unpack_from(f[0],d,i+2)[0],i+2+f[1]
def zs(d,i): e=d.index(b'\0',i); return d[i:e].decode('latin-1'),e+1
def parse(T,member):
    R={}; i=4; ix=0x1000
    while i+4<=len(T): n,l=struct.unpack_from('<HH',T,i); R[ix]=(l,T[i+4:i+2+n]); i+=2+n; ix+=1
    for l,d in R.values():
        if l not in(0x1504,0x1505): continue
        c,pr,fl,de,vs=struct.unpack_from('<HHIII',d,0); sz,j=num(d,16); nm,_=zs(d,j)
        if nm not in want or pr&0x80 or fl not in R: continue
        o=[]; todo=[fl]
        while todo:
            f=R[todo.pop(0)][1]; j=0
            while j+2<=len(f):
                if f[j]>=0xf0: j+=1; continue
                k,at=struct.unpack_from('<HH',f,j)
                if k==0x1511:
                    ty=struct.unpack_from('<I',f,j+4)[0]; q=j+8+(4 if (at>>2)&7 in(4,6) else 0); s,j=zs(f,q)
                    if s.lstrip('~')==nm or s.startswith('__vec'): o.append('%s attr 0x%x type %x'%(s,at,ty))
                elif k==0x150f:
                    ml=struct.unpack_from('<I',f,j+4)[0]; s,j=zs(f,j+8)
                    if s.lstrip('~')==nm:
                        m=R[ml][1]; q=0
                        while q+8<=len(m):
                            a,_,ty=struct.unpack_from('<HHI',m,q); q+=8+(4 if (a>>2)&7 in(4,6) else 0); ar=''
                            if ty in R and R[ty][0]==0x1009: ar=' parameters %d'%struct.unpack_from('<H',R[ty][1],14)[0]
                            o.append('%s attr 0x%x%s'%(s,a,ar))
                elif k==0x150d: ty=struct.unpack_from('<I',f,j+4)[0]; v,q=num(f,j+8); s,j=zs(f,q); o.append('member +0x%x %s%s'%(v,s,' (class %s)'%zs(R[ty][1],num(R[ty][1],16)[1])[0] if ty in R and R[ty][0] in(0x1504,0x1505) else ''))
                elif k==0x150e: s,j=zs(f,j+8)
                elif k==0x1400: ty=struct.unpack_from('<I',f,j+4)[0]; v,j=num(f,j+8); o.append('base +0x%x'%v)
                elif k==0x1409: j+=8
                elif k==0x1510: s,j=zs(f,j+8)
                elif k==0x1404: todo.append(struct.unpack_from('<I',f,j+4)[0]); j+=8
                elif k==0x1502: v,q=num(f,j+4); s,j=zs(f,q)
                else: o.append('UNKNOWN leaf %x, rest not read'%k); break
        got.setdefault((nm,sz,tuple(o)),[]).append(member)
while p+60<=len(b):
    h=b[p:p+60]; n=int(h[48:58]); d=b[p+60:p+60+n]; nm=h[:16].decode().strip(); p+=60+n+(n&1)
    if nm=='//': names=d; continue
    if nm=='/' or len(d)<20 or struct.unpack_from('<H',d,0)[0]!=0x14c: continue
    if nm[0]=='/' and nm[1:].isdigit(): nm=names[int(nm[1:]):].split(b'\0')[0].split(b'\n')[0].decode()
    ns=struct.unpack_from('<H',d,2)[0]; oh=struct.unpack_from('<H',d,16)[0]
    for i in range(ns):
        s=struct.unpack_from('<8sIIIIIIHHI',d,20+oh+40*i)
        if s[0].rstrip(b'\0')==b'.debug$T': parse(d[s[4]:s[4]+s[3]],os.path.basename(nm.replace('\\','/')))
for (nm,sz,o),m in got.items(): print(nm,'size',sz,'in',len(m),'objects:',*m[:12]); [print('   ',x) for x in o]
