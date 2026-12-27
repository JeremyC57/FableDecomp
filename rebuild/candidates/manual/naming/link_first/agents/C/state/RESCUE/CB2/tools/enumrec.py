"""enumrec.py ENUM.. : enumerators of an enum with their values, from the type records (LF_ENUM) of Ego_r.pdb and FableWin.pdb"""
import sys,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=sys.argv[1:]; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
from tpi import numleaf,cstr
def load(p):
    d=open(p,'rb').read(); o=struct.unpack_from('<I',d,4)[0]; ti=struct.unpack_from('<I',d,8)[0]; R={}
    while o<len(d)-4: ln,k=struct.unpack_from('<HH',d,o); R[ti]=(k,d[o+4:o+2+ln]); o+=ln+2; ti+=1
    return R
def fl(rec,i,out):
    b=rec[i][1]; o=0
    while o<len(b):
        k=struct.unpack_from('<H',b,o)[0]
        if k==0x1502: v,q=numleaf(b,o+4); n,q=cstr(b,q); out.append((v,n))
        elif k==0x1404: fl(rec,struct.unpack_from('<I',b,o+4)[0],out); return
        else: out.append((hex(k),'?')); return
        while q<len(b) and b[q]>=0xf0: q+=b[q]&0xf
        o=q
for p in ('Ego_r','FableWin'):
    rec=load(S+'research/tpi/%s.tpi'%p)
    for ti,(k,b) in rec.items():
        if k==0x1507:
            c,prop,u,f=struct.unpack_from('<HHII',b,0); n,q=cstr(b,12)
            if n in W and not prop&0x80: out=[]; fl(rec,f,out); print('==',p,n); [print('  ',v,x) for v,x in out]
