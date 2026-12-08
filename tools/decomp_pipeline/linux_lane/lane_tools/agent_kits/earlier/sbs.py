# sbs.py <obj> <symbol> <retail addr hex> <len>: capstone side-by-side (ours | retail), immediates of relocated fields kept as decoded
import sys,struct,os
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
src=open(os.path.join(os.path.dirname(__file__),"bytecmp.py")).read().split("bad=[j")[0]
sys.argv=[sys.argv[0]]+sys.argv[1:]
exec(src)
md=Cs(CS_ARCH_X86,CS_MODE_32)
def dis(b,base): return [f"{i.mnemonic} {i.op_str}" for i in md.disasm(bytes(b),base)]
a=dis(body,0); b=dis(r,0)
import difflib
for l in difflib.unified_diff(b,a,lineterm="",n=1): print(l)
