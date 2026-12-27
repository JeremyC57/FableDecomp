"""clsrec.py CLASS.. : own members of a class with their access (private/protected/public), read from the class records of Ego_r.pdb and FableWin.pdb: data (offset), statics, functions, base classes"""
import sys,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
from tpi import numleaf,cstr
A={1:'private',2:'protected',3:'public',0:'?'}
def load(p):
    d=open(p,'rb').read(); o=struct.unpack_from('<I',d,4)[0]; ti=struct.unpack_from('<I',d,8)[0]; R={}
    while o<len(d)-4: ln,k=struct.unpack_from('<HH',d,o); R[ti]=(k,d[o+4:o+2+ln]); o+=ln+2; ti+=1
    return R
def fl(rec,i,out):
    b=rec[i][1]; o=0
    while o<len(b):
        k=struct.unpack_from('<H',b,o)[0]; at=struct.unpack_from('<H',b,o+2)[0]
        if k==0x1511:
            q=o+8+(4 if (at>>2)&7 in(4,6) else 0); n,q=cstr(b,q); out.append((A[at&3],'function '+{1:'virtual ',2:'static ',4:'virtual ',6:'virtual '}.get((at>>2)&7,'')+n+(' (compiler-generated)' if at&0x100 else '')))
        elif k==0x150f:
            c,m=struct.unpack_from('<HI',b,o+2); n,q=cstr(b,o+8); M=rec[m][1]; j=0
            while j<len(M): a=struct.unpack_from('<H',M,j)[0]; j+=8+(4 if (a>>2)&7 in(4,6) else 0); out.append((A[a&3],'function '+('static ' if (a>>2)&7==2 else 'virtual ' if (a>>2)&7 in(1,4,6) else '')+n+' (overload)'+(' (compiler-generated)' if a&0x100 else '')))
        elif k==0x1400: off,q=numleaf(b,o+8); out.append((A[at&3],'base at 0x%x type 0x%x'%(off,struct.unpack_from('<I',b,o+4)[0])))
        elif k==0x1409: q=o+8
        elif k==0x150d: off,q=numleaf(b,o+8); n,q=cstr(b,q); out.append((A[at&3],'data 0x%x %s'%(off,n)))
        elif k==0x150e: n,q=cstr(b,o+8); out.append((A[at&3],'static data '+n))
        elif k==0x1510: n,q=cstr(b,o+8); out.append((A[at&3],'type '+n))
        elif k==0x1404: fl(rec,struct.unpack_from('<I',b,o+4)[0],out); q=o+8
        else: out.append(('?','leaf %x'%k)); return
        while q<len(b) and b[q]>=0xf0: q+=b[q]&0xf
        o=q
for p in ('Ego_r','FableWin'):
    rec=load(S+'research/tpi/%s.tpi'%p); seen=set()
    for ti,(k,b) in rec.items():
        if k in(0x1504,0x1505):
            c,prop,f=struct.unpack_from('<HHI',b,0); sz,q=numleaf(b,16); n,q=cstr(b,q)
            if n in sys.argv[1:] and not prop&0x80 and n not in seen:
                seen.add(n); out=[]; fl(rec,f,out); print('==',p,n,'size',hex(sz)); [print('  ',a,x) for a,x in out]
