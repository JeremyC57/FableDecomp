import sys,os
sys.path.insert(0,os.path.dirname(__file__))
import xdis
a=int(sys.argv[1],16); n=int(sys.argv[2],0)
xdis.md.skipdata=True
for i in xdis.md.disasm(xdis.rd(a,n),a): print('%08x  %-20s %s %s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str))
