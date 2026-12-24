"""sel1.py SYMBOL OBJ.. : COMDAT selection of the symbol in each object (NONE = ordinary section)"""
import sys,struct
def sel(p,want):
    b=open(p,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; sp,ns=struct.unpack_from('<II',b,8); st=sp+18*ns
    secsel={}; sec=None; i=0
    while i<ns:
        r=b[sp+18*i:sp+18*i+18]; nm=r[:8]
        if nm[:4]==b'\0\0\0\0': o=struct.unpack('<I',nm[4:])[0]; nm=b[st+o:b.index(b'\0',st+o)]
        nm=nm.rstrip(b'\0').decode('latin1'); v,s,t,c,a=struct.unpack('<IhHBB',r[8:])
        if c==3 and a and s>0 and s not in secsel:
            secsel[s]=b[sp+18*(i+1)+14]
        if nm==want and s>0: sec=s
        i+=1+a
    if sec is None: return 'undefined'
    fl=struct.unpack_from('<I',b,20+struct.unpack_from('<H',b,16)[0]+40*(sec-1)+36)[0]
    return ('COMDAT %d'%secsel.get(sec,0)) if fl&0x1000 else 'STRONG'
for p in sys.argv[2:]: print(p.split('/')[-1],sel(p,sys.argv[1]))
