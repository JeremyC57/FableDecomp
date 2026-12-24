# dis.py ADDR [LEN]: Fable.exe's function, call targets with their landed names
from lib import *
import capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); s=selfs()
ln={l.split('\t')[0]:int(l.split('\t')[2]) for l in open('rebuild/oracles/auto-re-candidates.tsv').read().split('\n')[1:] if l.count('\t')>2 and l.split('\t')[2].isdigit()}
a=sys.argv[1].lower().replace('0x',''); n=int(sys.argv[2]) if len(sys.argv)>2 else ln.get(a,64)
for i in md.disasm(bytes(rd(int(a,16),n)),int(a,16)):
    t=i.op_str; m=re.search(r'0x([0-9a-f]{5,8})',t); k=m and m.group(1).zfill(8)
    print('%08x %-8s %s%s'%(i.address,i.mnemonic,t,'   ; '+s[k] if k in s else ''))
