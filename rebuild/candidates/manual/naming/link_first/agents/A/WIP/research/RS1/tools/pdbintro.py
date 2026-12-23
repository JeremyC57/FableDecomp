"""pdbintro.py <pdb> <Class> ...: the virtual functions a class introduces, with the table offset its type record gives (LF_METHOD intro offsets)."""
import sys,struct,os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from base import *
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
from pdbslots import _types
def load(p):
    t=_types(p); _,o,i,hi,_=struct.unpack_from('<IIIII',t,0); rec={}
    while i<hi:
        n,k=struct.unpack_from('<HH',t,o); rec[i]=(k,t[o+4:o+2+n]); o+=2+n; i+=1
    return rec
def num(r,q):
    v=struct.unpack_from('<H',r,q)[0]
    return q+2+({0x8000:1,0x8001:2,0x8002:2,0x8003:4,0x8004:4}[v] if v>=0x8000 else 0)
def s(r,q): e=r.index(b'\0',q); return r[q:e].decode('latin-1'),e+1
def cls(rec):
    out={}
    for i,(k,r) in rec.items():
        if k in(0x1504,0x1505):
            cnt,prop,fl=struct.unpack_from('<HHI',r,0)
            if fl and not prop&0x80: out.setdefault(s(r,num(r,16))[0],fl)
    return out
def intro(rec,fl):
    res=[]
    while fl:
        k,r=rec[fl]; fl=0; q=0
        while q<len(r):
            if r[q]>=0xf0: q+=r[q]&15; continue
            l=struct.unpack_from('<H',r,q)[0]
            if l==0x1511: # onemethod
                a=struct.unpack_from('<H',r,q+2)[0]; m=(a>>2)&7; q2=q+8; off=None
                if m in(4,6): off=struct.unpack_from('<i',r,q2)[0]; q2+=4
                n,q=s(r,q2)
                if m in(1,4,5,6): res.append((off,n,m))
            elif l==0x150f:
                ml=struct.unpack_from('<I',r,q+4)[0]; n,q=s(r,q+8); kk,mr=rec[ml]; z=0
                while z+8<=len(mr):
                    a=struct.unpack_from('<H',mr,z)[0]; m=(a>>2)&7; z+=8
                    if m in(4,6): res.append((struct.unpack_from('<i',mr,z)[0],n,m)); z+=4
                    elif m in(1,5): res.append((None,n,m))
            elif l==0x150d: n,q=s(r,num(r,q+8))
            elif l==0x150e: n,q=s(r,q+8)
            elif l==0x1510: n,q=s(r,q+8)
            elif l==0x1400: q=num(r,q+8)
            elif l in(0x1401,0x1402): q=num(r,num(r,q+12))
            elif l==0x1409: q+=8
            elif l==0x1502: n,q=s(r,num(r,q+4))
            elif l==0x1404: fl=struct.unpack_from('<I',r,q+4)[0]; q+=8
            else: res.append(('?',hex(l),0)); break
    return res
if __name__=='__main__':
    rec=load(sys.argv[1]); C=cls(rec)
    for c in sys.argv[2:]:
        for off,n,m in sorted(intro(rec,C[c]),key=lambda x:(x[0] is None,x[0] or 0)): print(c, '+0x%x'%off if off is not None else 'override', n, 'pure' if m in(5,6) else '')
