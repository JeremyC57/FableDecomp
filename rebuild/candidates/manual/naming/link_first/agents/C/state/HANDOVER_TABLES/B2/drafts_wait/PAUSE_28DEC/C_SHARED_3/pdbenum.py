"""enum.py NAME..: enumerations of Ego_r.pdb and FableWin.pdb whose name contains NAME, with the enumerators"""
import struct,sys
S='$S'; sys.path.insert(0,S+'/lanes/CD2/ht/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen'); import pdbslots as P
def num(r,q):
    k=struct.unpack_from('<H',r,q)[0]
    if k<0x8000: return k,2
    f,n={0x8000:('<b',3),0x8001:('<h',4),0x8002:('<H',4),0x8003:('<i',6),0x8004:('<I',6)}[k]; return struct.unpack_from(f,r,q+2)[0],n
for pdb in('Ego_r','FableWin'):
    t=P._types(f'{S}/pdb/debug tlc/{pdb}.pdb'); _,o,i,hi,_=struct.unpack_from('<IIIII',t,0); F={}; E=[]
    while i<hi:
        n,k=struct.unpack_from('<HH',t,o)
        if k==0x1203: F[i]=(o+4,n-2)
        elif k==0x1507:
            c,p,u,fl=struct.unpack_from('<HHII',t,o+4); nm=t[o+16:t.index(b'\0',o+16)].decode('latin1')
            if any(a in nm for a in sys.argv[1:]) and not p&0x80: E.append((nm,c,fl))
        i+=1; o+=n+2
    for nm,c,fl in E:
        out=[]; q,z=F[fl]; e=q+z
        while q<e and struct.unpack_from('<H',t,q)[0]==0x1502:
            v,l=num(t,q+4); a=q+4+l; b=t.index(b'\0',a); out.append((t[a:b].decode('latin1'),v)); q=b+1
            while q<e and t[q]>=0xf0: q+=t[q]&15
        print(pdb,nm,c,out)
