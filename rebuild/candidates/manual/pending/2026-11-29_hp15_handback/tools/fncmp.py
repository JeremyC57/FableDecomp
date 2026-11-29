#!/usr/bin/env python3
"""fncmp.py <obj> <symbol-substring> <retail-hex-addr> [retail-len]: compare one function of an object with Fable.exe at an address,
relocation fields masked on both sides. Prints EQ/NEQ, the object length and the first differing offset; never bytes. python3 -I -B."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pk_all as K
obj, sub, addr = sys.argv[1:4]; va = int(addr, 16)
syms, secs, raw, relocs = K.coff(obj); fns = K.functions(syms, secs)
hits = [f for f in fns if sub in f]
for f in hits:
    sc, a0, a1, cls = fns[f]; b = raw(sc)[a0:a1]
    rels = [o - a0 for o, _, ty in relocs(sc) if a0 <= o < a1]
    n = int(sys.argv[4]) if len(sys.argv) > 4 else len(b)
    r = K.rd(va, len(b))
    m = bytearray(b); mr = bytearray(r)
    for o in rels:
        for k in range(4):
            if o + k < len(m): m[o + k] = 0; mr[o + k] = 0
    eq = bytes(m) == bytes(mr) and len(b) == n
    diff = next((i for i in range(len(b)) if m[i] != mr[i]), None)
    print('EQ' if eq else 'NEQ', f, 'objlen', len(b), 'retail_len', n, 'first_diff', diff, K.kind_of(secs, sc, cls))
if not hits: print('NO_SYMBOL', sub)
