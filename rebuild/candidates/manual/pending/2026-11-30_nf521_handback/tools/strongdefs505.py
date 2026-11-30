#!/usr/bin/env python3
"""strongdefs505.py <obj>: R504-8, stated before a definer-link run: the planted copy of <obj> adds exactly as many duplicates as <obj> has
strong external definitions: an external symbol defined in a non-COMDAT section, or in a COMDAT section whose selection is
IMAGE_COMDAT_SELECT_NODUPLICATES (1; VC7.1 /Gy functions). Pick-any (2) / same-size / exact-match / largest COMDATs never duplicate.
Prints the count and the names (no bytes)."""
import sys, struct
d = open(sys.argv[1], 'rb').read()
ns = struct.unpack_from('<H', d, 2)[0]; psym, nsym = struct.unpack_from('<II', d, 8); oh = struct.unpack_from('<H', d, 16)[0]
strt = d[psym + 18 * nsym:]
def nm(raw):
    if raw[:4] == b'\0\0\0\0':
        off = struct.unpack_from('<I', raw, 4)[0]; return strt[off:strt.index(b'\0', off)].decode('latin1')
    return raw.rstrip(b'\0').decode('latin1')
ch = [struct.unpack_from('<I', d, 20 + oh + 40 * k + 36)[0] for k in range(ns)]
sel = {}; syms = []; i = 0
while i < nsym:
    o = psym + 18 * i; n = nm(d[o:o + 8]); val, sec, typ, scl, naux = struct.unpack_from('<IhHBB', d, o + 8)
    if scl == 3 and naux and val == 0 and sec > 0 and (ch[sec - 1] & 0x1000) and sec not in sel:
        sel[sec] = d[psym + 18 * (i + 1) + 14]
    syms.append((n, sec, scl)); i += 1 + naux
strong = sorted(n for n, sec, scl in syms if scl == 2 and sec > 0 and (not (ch[sec - 1] & 0x1000) or sel.get(sec) == 1))
print(len(strong)); [print('  ' + x) for x in strong]
