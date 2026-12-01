#!/usr/bin/env python3
"""objcmp569.py <head.obj> <new.obj> <head leaf substr> <new leaf substr>: the leaf function's text section HEAD v new.
Prints the leaf symbols, sizes, whether the raw bytes are equal (relocation fields included as the compiler left them, usually 0),
whether the relocation offsets / types are equal, and the relocation symbol renames. No bytes are printed."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.environ.setdefault('PYTHONDONTWRITEBYTECODE', '1')
import importlib.util
spec = importlib.util.spec_from_file_location('nf', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'nf.py'))
def coff(path):
    import struct
    d = open(path, 'rb').read()
    ns = struct.unpack_from('<H', d, 2)[0]; psym, nsym = struct.unpack_from('<II', d, 8); oh = struct.unpack_from('<H', d, 16)[0]
    strt = d[psym + 18 * nsym:]
    def sname(raw):
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]; return strt[off:strt.index(b'\0', off)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    syms = {}; i = 0; sl = []
    while i < nsym:
        o = psym + 18 * i; raw = d[o:o + 8]; val, sec, typ, scl, naux = struct.unpack_from('<IhHBB', d, o + 8)
        syms[i] = sname(raw); sl.append((sname(raw), val, sec, scl)); i += 1 + naux
    secs = []
    for k in range(ns):
        o = 20 + oh + 40 * k; raw = d[o:o + 8]; nm = raw.rstrip(b'\0').decode('latin1')
        if nm.startswith('/'): off = int(nm[1:]); nm = strt[off:strt.index(b'\0', off)].decode('latin1')
        vs, va, rs, rp, rr, rl, nr, nl, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        data = d[rp:rp + rs] if rp else b''
        rel = [struct.unpack_from('<IIH', d, rr + 10 * j) for j in range(nr)]
        secs.append(dict(name=nm, data=data, rel=[(a, syms[s], t) for a, s, t in rel]))
    return secs, sl
def leafsec(path, leaf):
    secs, sl = coff(path)
    c = [(n, sec) for n, v, sec, scl in sl if scl == 2 and sec > 0 and secs[sec - 1]['name'].startswith('.text') and leaf in n]
    if not c: return None, None
    # prefer an exact match
    ex = [x for x in c if x[0] == leaf]
    n, sec = (ex or c)[0]
    return n, secs[sec - 1]
h, n, hl, nl = sys.argv[1:5]
hn, hs = leafsec(h, hl); nn, ns = leafsec(n, nl)
print('head leaf', hn, len(hs['data']) if hs else None)
print('new  leaf', nn, len(ns['data']) if ns else None)
if not hs or not ns: print('LEAF_NOT_FOUND'); sys.exit()
raw = hs['data'] == ns['data']
ro = [(a, t) for a, s, t in hs['rel']] == [(a, t) for a, s, t in ns['rel']]
ren = sorted({(a2, b2) for (_, a2, _), (_, b2, _) in zip(hs['rel'], ns['rel']) if a2 != b2})
for a2, b2 in ren: print('RENAME', a2, '->', b2)
print('LEAF %s %d/%d RELOC_OFFSETS_%s' % ('RAW_EQUAL' if raw else 'RAW_DIFF', len(hs['data']), len(ns['data']), 'EQUAL' if ro else 'DIFF'))
