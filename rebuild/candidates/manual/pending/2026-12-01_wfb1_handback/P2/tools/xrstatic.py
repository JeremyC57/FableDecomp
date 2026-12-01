#!/usr/bin/env python3
"""xrstatic.py <obj> <static symbol> <retail va hex>: relocations of the text section that holds a STATIC symbol (e.g. _$E2, which nf.py xr
cannot find: it looks for external symbols), each resolved against Fable.exe at the same offset (DIR32: the stored dword; REL32: the call /
jump target). Prints target, type, symbol. No bytes are printed."""
import sys, os, struct
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, 'objcmp569.py'), encoding='utf-8').read().split("h, n, hl, nl = sys.argv[1:5]")[0]
g = {'__file__': os.path.join(here, 'objcmp569.py'), '__name__': 'defs'}; exec(compile(src, 'defs', 'exec'), g)
obj, sym, va = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
secs, sl = g['coff'](obj)
sec = [s for n, v, s, scl in sl if n == sym and s > 0][0]; S = secs[sec - 1]
d = open(os.environ['FABLE_EXE'], 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]
def rd(a):
    for i in range(ns):
        o = pe + 24 + oh + 40 * i; vs, rva, rs, ro = struct.unpack_from('<IIII', d, o + 8)
        if rva + 0x400000 <= a < rva + 0x400000 + vs: return struct.unpack_from('<I', d, ro + a - rva - 0x400000)[0]
print('section', S['name'], 'size', len(S['data']), 'symbol', sym)
for off, s, t in S['rel']:
    x = rd(va + off); tgt = x if t == 6 else (va + off + 4 + x) & 0xffffffff
    print('+%#04x\t%08x\t%s\t%s' % (off, tgt, {6: 'DIR32', 20: 'REL32'}.get(t, t), s))
