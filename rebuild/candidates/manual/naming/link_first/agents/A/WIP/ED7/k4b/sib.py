"""sib.py OBJ : UpdateDiskCacheTexture against Fable.exe 0x00B2D330: the instructions that differ, and the context"""
import os,sys,struct; A=sys.argv[1:]; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs; import capstone
e=open(os.environ['FABLE_EXE'],'rb').read(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); pe=struct.unpack_from('<I',e,60)[0]; o=pe+24+struct.unpack_from('<H',e,pe+20)[0]; va,rs,ro=struct.unpack_from('<III',e,o+12)
F=funcs(A[0]); n=[s for s in F if 'UpdateDiskCacheTexture' in s][0]; b=bytes(F[n][1]); R=set()
for r in F[n][2]: R.update(range(r[0],r[0]+4))
a=0xb2d330; r=e[ro+a-0x400000-va:ro+a-0x400000-va+len(b)]; d=[i for i in range(len(b)) if b[i]!=r[i] and i not in R]; print(len(b),'bytes,',len(d),'differ at',[hex(a+i) for i in d[:8]])
if d:
    for t,x in(('Fable.exe',r),('ours',b)):
        print(t)
        for q in md.disasm(x,a):
            if a+d[0]-int(A[1] if len(A)>1 else '30')<=q.address<=a+d[0]+24: print('  %x %s %s'%(q.address,q.mnemonic,q.op_str))
