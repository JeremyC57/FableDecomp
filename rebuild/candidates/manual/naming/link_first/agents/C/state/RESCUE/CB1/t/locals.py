"""locals.py OBJ_PART FUNC_PART [PDB]: scopes and local names (S_BLOCK32, S_REGREL32, S_BPREL32, S_REGISTER, S_LDATA32) of a function in FableWin.pdb's module symbols"""
import os,sys,struct
S=os.environ['S']; sys.dont_write_bytecode=True; sys.path.insert(0,S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import srclines as M
P=[v for v in vars(M).values() if isinstance(v,type)][0]; p=P(sys.argv[3] if len(sys.argv)>3 else S+'/pdb/debug tlc/FableWin.pdb')
for m,(sn,sy,_,_) in p.modules().items():
    if sys.argv[1].lower() not in m or sn==0xffff: continue
    print(m)
    if 1:
        d=p.stream(sn)[:sy]
        o=4; on=False; dep=0
        while o+4<=len(d):
            n,k=struct.unpack_from('<HH',d,o); b=d[o+4:o+2+n]; o+=2+n
            if n<2: break
            nm=lambda q: b[q:].split(b'\0',1)[0].decode('latin1')
            pn=lambda q: b[q+1:q+1+b[q]].decode('latin1')
            f=nm if k>=0x1100 else pn
            if k in(0x110f,0x1110,0x100a,0x100b,0x1147): on=sys.argv[2] in f(35 if k>=0x1100 else 35); dep=0
            if not on: continue
            if k in(0x110f,0x1110,0x100a,0x100b): print('PROC',f(35)); dep=1
            elif k in(0x1103,0x0207): print('  '*dep+'{ block +%x'%struct.unpack_from('<I',b,12)[0]); dep+=1
            elif k==6: dep-=1; print('  '*dep+'}')
            elif k in(0x1111,): print('  '*dep+'local type %x %s'%(struct.unpack_from('<I',b,4)[0],f(10)))
            elif k in(0x110b,0x1006): print('  '*dep+'local type %x %s'%(struct.unpack_from('<I',b,4)[0],f(8)))
            elif k in(0x1106,0x1001): print('  '*dep+'register %s'%f(6))
            elif k in(0x110c,): print('  '*dep+'static %s'%f(10))
            else: print('  '*dep+'rec %04x'%k)
            if dep<=0: on=False
