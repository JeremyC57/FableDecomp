"""disf.py OBJ SUBSTRING : disassembly of every function whose symbol contains SUBSTRING, with relocation names"""
import sys,os,struct
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
import subprocess
if 'capstone' not in sys.modules:
    try: import capstone
    except ImportError: os.execv(os.environ['L']+'/venv/bin/python',['python']+sys.argv)
from capstone import *
p,s=sys.argv[1:3]; D=open(p,'rb').read(); S,y=coff(p); m=Cs(CS_ARCH_X86,CS_MODE_32)
for v in y.values():
    if s in v['name'] and v['sec']>0 and v['cls']==2:
        k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); R={ra:y[i]['name'] for ra,i,t in S[k]['rel']}; print('==',v['name'][:110],sz)
        for i in m.disasm(D[pr:pr+sz],0): print('  %3x %-22s %s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str,' '.join(n[:70] for r,n in R.items() if i.address<=r<i.address+i.size)))
