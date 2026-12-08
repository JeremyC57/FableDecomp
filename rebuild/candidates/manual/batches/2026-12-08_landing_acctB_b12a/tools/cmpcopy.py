#!/usr/bin/env python3
"""cmpcopy.py <a.obj> <b.obj> <substr>... -- compare function COMDATs (bytes, reloc symbols, selection) between two objects."""
import sys, struct
def coff(path):
    d = open(path, 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs = []
    for k in range(nsec):
        s = struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40)
        secs.append(dict(size=s[3], ptr=s[4], rel=s[5], nrel=s[7], flags=s[9]))
    syms = {}; sel = {}; i = 0; names = {}
    while i < nsym:
        o = symp + i * 18; val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', d, o + 8)
        n = nm(o); names[i] = n
        if aux and cls == 3 and val == 0 and sec > 0:
            sel[sec] = d[o + 18 + 14]
        if cls == 2 and sec > 0 and typ == 0x20: syms[n] = sec
        i += 1 + aux
    def body(n):
        s = secs[syms[n] - 1]; raw = bytearray(d[s['ptr']:s['ptr'] + s['size']]); rel = []
        for r in range(s['nrel']):
            va, si, ty = struct.unpack_from('<IIH', d, s['rel'] + r * 10)
            rel.append((va, names.get(si), ty)); raw[va:va + 4] = b'\0\0\0\0'
        return bytes(raw), rel, sel.get(syms[n])
    return syms, body
A, ba = coff(sys.argv[1]); B, bb = coff(sys.argv[2])
for pat in sys.argv[3:]:
    for n in sorted(x for x in A if pat in x):
        if n not in B: print('ONLY_A', n[:110], len(ba(n)[0])); continue
        x, y = ba(n), bb(n)
        print('SAME' if x == y else 'DIFF', 'len %d/%d bytes %s relocs %s sel %s/%s' % (len(x[0]), len(y[0]), x[0] == y[0], x[1] == y[1], x[2], y[2]), n[:110])
