#!/usr/bin/env python3
"""comdat_cmp.py <symbol> <a.obj> <b.obj> : object-level comparison of the COMDAT section that defines <symbol> in two COFF objects:
COMDAT selection, section size, raw section bytes, and the relocation list (offset, type, target symbol name). Prints one line per
field and a last line `IDENTICAL` or `DIFFERENT`; exit 0 only when identical (EXTRA_RULES 2026-11-24 condition 1: bytes, relocation
symbols and COMDAT selection, compared on the two objects, not by form)."""
import sys, struct, hashlib
def read(path, want):
    d = open(path, 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40) for k in range(nsec)]
    syms = {}; sel = {}; i = 0
    while i < nsym:
        o = symp + i * 18; name = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        syms[i] = name
        if cls == 3 and naux and val == 0 and sec > 0 and name.startswith('.'):
            sel.setdefault(sec, struct.unpack_from('<B', d, o + 18 + 14)[0])
        if name == want and sec > 0 and cls == 2: hit = (sec, val)
        i += 1 + naux
    sec, val = hit; s = secs[sec - 1]; size, ptr, rel, nrel = s[3], s[4], s[5], s[7]
    raw = d[ptr:ptr + size]
    rels = [struct.unpack_from('<IIH', d, rel + 10 * k) for k in range(nrel)]
    rels = [(va, ty, syms.get(si, '?')) for va, si, ty in rels]
    return dict(selection=sel.get(sec), size=size, value=val, bytes=hashlib.sha1(raw).hexdigest(), relocs=rels)
sym, a, b = sys.argv[1:4]; x, y = read(a, sym), read(b, sym); same = True
for k in ('selection', 'size', 'value', 'bytes'):
    ok = x[k] == y[k]; same &= ok; print(f'{k}\t{x[k]}\t{y[k]}\t{"same" if ok else "DIFF"}')
ok = x['relocs'] == y['relocs']; same &= ok
print(f'relocs\t{len(x["relocs"])}\t{len(y["relocs"])}\t{"same" if ok else "DIFF"}')
for r in x['relocs']: print(f'  reloc\t+{r[0]:x}\ttype {r[1]}\t{r[2]}')
print('IDENTICAL' if same else 'DIFFERENT'); sys.exit(0 if same else 1)
