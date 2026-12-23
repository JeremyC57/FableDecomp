#!/usr/bin/env python3
"""meth2.py REGEX : methods (name, compgen flag, access) + members of matching classes in Ego_r and FableWin type streams"""
import struct,sys,re
sys.path.insert(0,'/opt/fable_lane/wt_b4/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
from tpi import numleaf,cstr
def load(path):
    d=open(path,"rb").read(); hs=struct.unpack_from("<I",d,4)[0]; ti=struct.unpack_from("<I",d,8)[0]; o=hs; rec={}
    while o<len(d)-4:
        ln,k=struct.unpack_from("<HH",d,o); rec[ti]=(k,d[o+4:o+2+ln]); o+=ln+2; ti+=1
    return rec
def pad(b,o):
    while o<len(b) and b[o]>=0xf0: o+=b[o]&0xf
    return o
pat=re.compile(sys.argv[1])
for p in ('Ego_r','FableWin'):
    rec=load('/opt/fable_lane/p9_b4/tpi/'+p+'.tpi')
    def tn(t):
        if t in rec:
            k,b=rec[t]
            try:
                if k in(0x1504,0x1505): sz,q=numleaf(b,16); return cstr(b,q)[0]
                if k==0x1507: return cstr(b,12)[0]
                if k==0x1002: return tn(struct.unpack_from('<I',b,0)[0])+'*'
                if k==0x1001: return tn(struct.unpack_from('<I',b,0)[0])+' cv'
                if k==0x1503: return tn(struct.unpack_from('<I',b,0)[0])+'[]'
            except Exception: pass
            return '%x:%x'%(k,t)
        return 'T%x'%t
    def args(t):
        if t not in rec: return ''
        k,b=rec[t]
        if k==0x1009: al=struct.unpack_from('<I',b,16)[0]
        elif k==0x1008: al=struct.unpack_from('<I',b,8)[0]
        else: return '?'
        ab=rec[al][1]; n=struct.unpack_from('<I',ab,0)[0]
        return ', '.join(tn(struct.unpack_from('<I',ab,4+4*i)[0]) for i in range(n))
    for ti,(k,b) in rec.items():
        if k not in (0x1504,0x1505): continue
        cnt,prop,fl=struct.unpack_from("<HHI",b,0)
        if prop&0x80: continue
        sz,q=numleaf(b,16); nm,q=cstr(b,q)
        if not pat.search(nm): continue
        print('==',p,'%x'%ti,'struct' if k==0x1505 else 'class',nm,'size %x'%sz,'prop %x'%prop)
        fb=rec[fl][1]; o=0
        while o<len(fb):
            lk=struct.unpack_from("<H",fb,o)[0]; o0=o
            if lk==0x1511:
                attr,t=struct.unpack_from("<HI",fb,o+2); q=o+8
                if ((attr>>2)&7) in (4,6): q+=4
                n,q=cstr(fb,q); print('  M',n,'(',args(t),') compgen=%d acc=%d'%((attr>>8)&1,attr&3)); o=pad(fb,q)
            elif lk==0x150f:
                c,ml=struct.unpack_from("<HI",fb,o+2); n,q=cstr(fb,o+8); mb=rec[ml][1]; r=0
                for i in range(c):
                    a,_,t=struct.unpack_from('<HHI',mb,r); r+=8
                    if ((a>>2)&7) in (4,6): r+=4
                    print('  M',n,'(',args(t),') compgen=%d acc=%d'%((a>>8)&1,a&3))
                o=pad(fb,q)
            elif lk==0x150d:
                attr,t=struct.unpack_from("<HI",fb,o+2); off,q=numleaf(fb,o+8); n,q=cstr(fb,q); print('  D +%x %s %s'%(off,tn(t),n)); o=pad(fb,q)
            elif lk==0x150e: n,q=cstr(fb,o+8); o=pad(fb,q)
            elif lk==0x1400: _,q=numleaf(fb,o+8); print('  B',tn(struct.unpack_from('<I',fb,o+4)[0])); o=pad(fb,q)
            elif lk in(0x1510,): n,q=cstr(fb,o+8); o=pad(fb,q)
            else: print('  leaf %x stop'%lk); break
        break
