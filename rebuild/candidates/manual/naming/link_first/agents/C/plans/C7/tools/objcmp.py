"""objcmp.py OBJ SYMBOL ADDR : the COMDAT of SYMBOL against retail bytes at ADDR (relocation fields masked) + where its relocations point in retail."""
import struct, sys; sys.path.insert(0,'.')
from base import S
EXE=None
def exe():
    global EXE
    if EXE is None: EXE=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
    return EXE
def coff(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,o,c=struct.unpack_from('<HHIIIHH',b); st=ps+18*ns
    def nm(x): return b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0].decode('latin1') if x[:4]==b'\0'*4 else x.rstrip(b'\0').decode('latin1')
    sec=[struct.unpack_from('<8sIIIIIIHHI',b,20+o+40*i) for i in range(n)]
    sy=[];i=0
    while i<ns:
        q=struct.unpack_from('<8sIhHBB',b,ps+18*i); sy.append((nm(q[0]),q[1],q[2],q[4])); sy+= [None]*q[5]; i+=1+q[5]
    return b,sec,sy
def fun(p,sym):
    b,sec,sy=coff(p)
    for s in sy:
        if s and s[0]==sym and s[2]>0:
            x=sec[s[2]-1]; d=b[x[4]:x[4]+x[3]]; R=[struct.unpack_from('<IIH',b,x[5]+10*k) for k in range(x[7])]
            return d[s[1]:],[(r[0]-s[1],sy[r[1]][0],r[2]) for r in R if r[0]>=s[1]]
def cmp(p,sym,a):
    f=fun(p,sym)
    if not f: return 'NOSYM',[]
    d,R=f; e=exe()[a-0x400000:a-0x400000+len(d)]; m=bytearray(d); r=bytearray(e); T=[]
    for o,s,t in R:
        v=struct.unpack_from('<I',e,o)[0]; T.append((s,(a+o+4+v)&0xffffffff if t==20 else v)); m[o:o+4]=r[o:o+4]=b'\0'*4
    k=next((i for i in range(len(m)) if m[i]!=r[i]),-1)
    return ('MATCH' if k<0 else 'DIFF@%x'%k)+' len %d'%len(d),T
if __name__=='__main__':
    r,T=cmp(sys.argv[1],sys.argv[2],int(sys.argv[3],16)); print(r)
    for s,t in T: print('   %08x %s'%(t,s))
