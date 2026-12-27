# dd.sh OBJ SYMPART ADDR LEN: disassembly of the object's copy and of Fable.exe side by side (diff)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/e.sh
python3 - "$@" <<'P'
import sys,os,subprocess
o,s,a,n=sys.argv[1:5]; a=int(a,16); n=int(n)
src=open(os.environ['L']+'/tools/q.py').read(); exec(src[:src.index('P=pickle')]); exec(src[src.index('def secs'):src.index('import census_pairs')])
import struct
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; k=struct.unpack_from('<H',b,pe+6)[0]; q=pe+24+struct.unpack_from('<H',b,pe+20)[0]
for i in range(k):
    v,r=struct.unpack_from('<I',b,q+i*40+12)[0]+0x400000,struct.unpack_from('<I',b,q+i*40+20)[0]; z=struct.unpack_from('<I',b,q+i*40+16)[0]
    if v<=a<v+z: raw=b[r+a-v:r+a-v+n]
from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32)
f=lambda x:[i.mnemonic+' '+i.op_str if i.mnemonic!='call' else 'call' for i in md.disasm(x,0)]
c=[v[0] for kk,v in secs(o).items() if s in kk[1] and kk[0].startswith('.text')][0]
import difflib
print('\n'.join(difflib.ndiff(f(bytes(c)),f(raw))))
P
