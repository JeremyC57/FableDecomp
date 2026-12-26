"""compgen.py CLASS: constructors and destructor of the class in the class records of Ego_r.pdb and FableWin.pdb, with the compiler-generated bit"""
import sys,struct,os
S='/tmp/claude-0/s/912842151751/scratchpad'; sys.path.insert(0,S+'/lanes/CB3/ht/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen'); import pdbslots as P
num=lambda r,q:(2 if struct.unpack_from('<H',r,q)[0]<0x8000 else {0x8000:3,0x8001:4,0x8002:4,0x8003:6,0x8004:6}[struct.unpack_from('<H',r,q)[0]])
C=sys.argv[1]; leaf=C.split('::')[-1].encode()
for pdb in('Ego_r','FableWin'):
    t=P._types(f'{S}/pdb/debug tlc/{pdb}.pdb'); _,o,i,hi,_=struct.unpack_from('<IIIII',t,0); F={}; cl=[]; ML={}
    while i<hi:
        n,k=struct.unpack_from('<HH',t,o)
        if k==0x1203: F[i]=(o+4,n-2)
        elif k==0x1206: ML[i]=(o+4,n-2)
        elif k in(0x1504,0x1505):
            r=t[o+4:o+2+n]; q=16+num(r,16)
            if r[q:].split(b'\0')[0].decode('latin-1')==C and not struct.unpack_from('<H',r,2)[0]&0x80: cl.append(struct.unpack_from('<I',r,4)[0])
        o+=2+n; i+=1
    seen=set()
    for f in cl:
        a,n=F[f]; r=t[a:a+n]; q=0; out=[]
        while q<n:
            if r[q]>=0xf0: q+=r[q]&15; continue
            k=struct.unpack_from('<H',r,q)[0]; q+=2
            st=lambda q:(r[q:r.index(b'\0',q)],r.index(b'\0',q)+1)
            if k in(0x1400,): q+=6; q+=num(r,q); continue
            if k in(0x1401,0x1402): q+=10; q+=num(r,q); q+=num(r,q); continue
            if k==0x1409: q+=6; continue
            if k==0x1404: q+=6; continue
            if k==0x150d: q+=6; q+=num(r,q); _,q=st(q); continue
            if k in(0x150e,0x1510): q+=6; _,q=st(q); continue
            if k==0x150f:
                c,m=struct.unpack_from('<HI',r,q); nm,q=st(q+6)
                if nm in(leaf,b'~'+leaf,b'operator='):
                    b,ln=ML[m]; z=0; x=t[b:b+ln]
                    while z<ln:
                        at=struct.unpack_from('<H',x,z)[0]; z+=8+(4 if (at>>2)&7 in(4,6) else 0); out.append((nm.decode(),'COMPGEN' if at&0x100 else 'written'))
                continue
            if k==0x1511:
                at=struct.unpack_from('<H',r,q)[0]; q+=6+(4 if (at>>2)&7 in(4,6) else 0); nm,q=st(q)
                if nm in(leaf,b'~'+leaf,b'operator='): out.append((nm.decode(),'COMPGEN' if at&0x100 else 'written'))
                continue
            out.append(('unknown leaf',hex(k))); break
        seen.add(tuple(out))
    for x in seen: print(pdb,C,x)
