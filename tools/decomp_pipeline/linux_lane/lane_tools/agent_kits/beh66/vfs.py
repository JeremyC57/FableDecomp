# vfs.py <Class> [n]: dump n slots of the retail vftable (RTTI) with bound / PDB names
import sys,os,struct,subprocess
cls=sys.argv[1]; n=int(sys.argv[2]) if len(sys.argv)>2 else 24
out=subprocess.run(['python3',os.environ['A']+'/tools/vft.py',cls],capture_output=True,text=True).stdout.split()
va=int(out[1],16)
pe=open(os.environ['FABLE_EXE'],'rb').read()
import re
e=struct.unpack_from('<I',pe,0x3c)[0]; ns=struct.unpack_from('<H',pe,e+6)[0]; so=e+24+struct.unpack_from('<H',pe,e+20)[0]
secs=[struct.unpack_from('<8sIIII',pe,so+40*i) for i in range(ns)]
def rd(v):
    for nm,vs,vaa,rs,ro in secs:
        if 0x400000+vaa<=v<0x400000+vaa+max(vs,rs): return struct.unpack_from('<I',pe,ro+v-0x400000-vaa)[0]
W=os.environ['W']
ss={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    f=l.split('\t'); ss.setdefault(f[0],f[1])
for i in range(n):
    x=rd(va+4*i)
    if x is None or not (0x401000<=x<0xc00000): break
    print(i,'%08x'%x, ss.get('%08x'%x,'-')[:110])
