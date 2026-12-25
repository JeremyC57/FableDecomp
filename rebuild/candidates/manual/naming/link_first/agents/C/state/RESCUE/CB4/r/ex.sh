# ex.sh ADDR LEN: disassembly of Fable.exe with call targets and their landed names
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh
python3 - "$@" <<'P'
import sys,os,struct
a=int(sys.argv[1],16); n=int(sys.argv[2])
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; k=struct.unpack_from('<H',b,pe+6)[0]; q=pe+24+struct.unpack_from('<H',b,pe+20)[0]
for i in range(k):
    v,r=struct.unpack_from('<I',b,q+i*40+12)[0]+0x400000,struct.unpack_from('<I',b,q+i*40+20)[0]; z=struct.unpack_from('<I',b,q+i*40+16)[0]
    if v<=a<v+z: raw=b[r+a-v:r+a-v+n]
N={l[:8]:l.split('\t')[1] for l in open('/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/oracles/self_symbols.tsv')}
from capstone import *
for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(raw,a):
    x=''
    if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'): x=N.get('%08x'%int(i.op_str,16),'?')
    print('%08x %s %s %s'%(i.address,i.mnemonic,i.op_str,x))
P
