"""alivecmp.py : IS_THING_ALIVE<const CThing*> of 005b4eba and 006bffd0 (new objects) against Fable.exe 0x00436380, and the address retail's own code calls at that reference"""
import os,sys,struct
sys.path.insert(0,os.environ['KEEP']); sys.argv[1:]=[]
import curetable as C
b=open(os.environ['FABLE_EXE'],'rb').read(); N='??$IS_THING_ALIVE@PBVCThing@@@@YI_NABQBVCThing@@@Z'; o=0x436380-0x400000
for a in ('005b4eba','006bffd0'):
    F=C.read(os.environ['L']+'/gsd/n/%s.obj'%a)[0]; v=F.get(N); x=v[0]; m={i for r in v[1] for i in range(r[0],r[0]+4)}
    print(a,'selection',v[2],len(x),'bytes, differ at',[i for i in range(len(x)) if i not in m and x[i]!=b[o+i]],v[1])
    for k,w in F.items():
        for r in w[1]:
            if r[2]==N: q=int(a,16)+r[0]; print('  called in',k[:50],'+0x%x; retail calls 0x%08X'%(r[0],(q+4+struct.unpack('<i',b[q-0x400000:q-0x400000+4])[0])&0xffffffff))
