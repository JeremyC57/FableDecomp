#!/usr/bin/env python3
"""dis.py retail <hexva> <len>  |  dis.py obj <obj> <symbol-substring>
Mnemonic listing (capstone, x86-32) of a retail function or of one object function, relocation fields shown as `R`.
Output goes to work/ only (never handed back: it is a disassembly of retail code). python3 -I -B."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pk_all as K
import capstone
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def show(b, base, rels=(), names=None):
    rs = set(rels)
    for i in md.disasm(b, base):
        tag = ''
        for o in range(i.address - base, i.address - base + i.size):
            if o in rs: tag = '  R:' + (names.get(o, '') if names else '')
        print(f'{i.address - base:5x}  {i.mnemonic:8s} {i.op_str}{tag}')
if sys.argv[1] == 'retail':
    va = int(sys.argv[2], 16); n = int(sys.argv[3]); show(K.rd(va, n), va)
else:
    obj, sub = sys.argv[2], sys.argv[3]
    syms, secs, raw, relocs = K.coff(obj); fns = K.functions(syms, secs)
    for f in fns:
        if sub not in f: continue
        sc, a0, a1, cls = fns[f]; b = raw(sc)[a0:a1]
        rl = [(o - a0, t) for o, t, ty in relocs(sc) if a0 <= o < a1]
        print('##', f, len(b))
        show(b, 0, [o for o, _ in rl], {o: str(t) for o, t in rl}); break
