"""c2fn.py <entry_va> : recursive-descent disassembly of one c2.dll function (the DLL is block-reordered, so linear
disassembly does not follow a function). Prints the reached instructions in address order, a blank line at each gap,
`>` marking jump targets. Reads $A/c2/c2.dll (base 0x10700000; .text RVA == file offset)."""
import sys, os
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM
d = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "c2", "c2.dll"), "rb").read()
B = 0x10700000
md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True
seen = {}; targets = set(); work = [int(a, 16) for a in sys.argv[1:]]
while work:
    va = work.pop()
    while va not in seen:
        try: i = next(md.disasm(d[va - B: va - B + 16], va))
        except StopIteration: break
        seen[va] = i
        m = i.mnemonic
        if m.startswith("j") or m.startswith("loop"):
            if i.operands and i.operands[0].type == X86_OP_IMM:
                t = i.operands[0].imm & 0xFFFFFFFF; targets.add(t); work.append(t)
            if m == "jmp": break
        elif m.startswith("ret") or m == "int3": break
        va += i.size
prev = None
for va in sorted(seen):
    i = seen[va]
    if prev is not None and prev != va: print()
    print(f"{'>' if va in targets else ' '}{va:08x}  {i.mnemonic} {i.op_str}")
    prev = va + i.size
