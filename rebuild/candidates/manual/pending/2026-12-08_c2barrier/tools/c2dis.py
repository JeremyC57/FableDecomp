"""dis.py <start_va> [n_insn | end_va] : linear capstone disassembly of the c2.dll copy ($A/c2/c2.dll, base 0x10700000, .text RVA == file offset)."""
import sys, os
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
d = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "c2", "c2.dll"), "rb").read()
va = int(sys.argv[1], 16); lim = int(sys.argv[2], 0) if len(sys.argv) > 2 else 60
md = Cs(CS_ARCH_X86, CS_MODE_32); n = 0
for i in md.disasm(d[va - 0x10700000: va - 0x10700000 + 4000], va):
    if lim >= 0x10000000 and i.address >= lim: break
    print(f"{i.address:08x}  {i.bytes.hex():20} {i.mnemonic} {i.op_str}"); n += 1
    if lim < 0x10000000 and n >= lim: break
