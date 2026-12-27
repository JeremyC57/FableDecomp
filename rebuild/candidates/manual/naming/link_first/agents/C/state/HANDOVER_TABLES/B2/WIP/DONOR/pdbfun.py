"""pdbfun.py PDB MODULE_PART NAME_PART [LIST]: blocks, locals and line numbers of the functions with NAME_PART in a module; LIST: only the names of all functions of the module"""
import sys,struct; S='@SCRATCH@'; sys.path.insert(0,S+'/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb'); import msf
ns,out,read=msf.streams(sys.argv[1]); d=read(3); ms=struct.unpack_from('<I',d,24)[0]; p=64; e=64+ms; M=[]
while p<e:
    st,sb,ol,cl=struct.unpack_from('<HIII',d,p+34); q=p+64; a=d.index(b'\0',q); n=d[q:a].decode('latin1'); b=d.index(b'\0',a+1); M.append((n,st,sb,ol,cl)); p=(b+1+3)&~3
Z=lambda r,k:(r[k+1:k+1+r[k]] if OLD else r[k:].split(b'\0')[0]).decode('latin1')
for n,st,sb,ol,cl in M:
    if sys.argv[2].lower() not in n.lower() or st==0xffff: continue
    B=read(st); b=B[:sb]; o=4; dep=0; on=False; print('MODULE',n,'symbols',sb,'old lines',ol,'c13',cl); F=[]
    while o+4<=len(b):
        l,t=struct.unpack_from('<HH',b,o); r=b[o+4:o+2+l]
        if l<2: break
        OLD=t<0x1100
        if t in(0x110f,0x1110,0x100a,0x100b):
            ln,=struct.unpack_from('<I',r,12); off,seg=struct.unpack_from('<IH',r,28); nm=Z(r,35); F.append(nm); dep=1; on=len(sys.argv)<5 and sys.argv[3] in nm
            if on: print('FUNC',nm,'len',ln,'off %x seg %d'%(off,seg)); cur=(off,seg,ln)
        elif t in(0x1103,0x207):
            dep+=1
            if on: ln,off=struct.unpack_from('<II',r,8); print('  '*dep+'{ block +%x len %d'%(off-cur[0],ln))
        elif t==6:
            dep-=1
            if dep==0: on=False
        elif on and t in(0x110b,0x1006,0x200): x,ty=struct.unpack_from('<iI',r,0); print('  '*dep+'  local [ebp%+d] type %x %s'%(x,ty,Z(r,8)))
        elif on and t in(0x1111,): x,ty=struct.unpack_from('<iI',r,0); print('  '*dep+'  regrel %+d type %x %s'%(x,ty,Z(r,10)))
        elif on and t in(0x1106,0x1001): ty,rg=struct.unpack_from('<IH',r,0); print('  '*dep+'  reg %d type %x %s'%(rg,ty,Z(r,6)))
        elif on and t not in (0x1012,): print('  '*dep+'  sym %x'%t, r[:40])
        o+=2+l
    if len(sys.argv)>4: print('\n'.join(F))
