#!/usr/bin/env python3
"""Compare HEAD vs renamed COFF objects: every non-debug section's bytes and its relocations (offset, type, target symbol
with the old class token mapped to the new one) must be equal. Usage: objcmp.py HEADWD NEWWD"""
import os, sys, struct, glob

MAP = [("CHandleBasedMemoryPool_012b4098", "PKCHandleBasedMemoryPool")]
def m(s):
    for o, n in MAP: s = s.replace(o, n)
    return s

def coff(p):
    b = open(p, "rb").read()
    mach, nsec, _, symp, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strt = symp + nsym * 18
    def name(raw):
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]; e = b.index(b"\0", strt + off); return b[strt + off:e].decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")
    syms = {}; i = 0
    while i < nsym:
        r = b[symp + i * 18: symp + i * 18 + 18]; syms[i] = name(r[:8]); i += 1 + r[17]
    secs = []
    for k in range(nsec):
        h = b[20 + opt + k * 40: 20 + opt + (k + 1) * 40]
        sn = h[:8].rstrip(b"\0").decode("latin-1")
        size, ptr, rptr, _, nrel = struct.unpack_from("<IIIIH", h, 16)[0], *struct.unpack_from("<IIIH", h, 20)
        size = struct.unpack_from("<I", h, 16)[0]; ptr = struct.unpack_from("<I", h, 20)[0]; rptr = struct.unpack_from("<I", h, 24)[0]
        nrel = struct.unpack_from("<H", h, 32)[0]
        if sn.startswith(".debug"): continue
        data = b[ptr:ptr + size] if ptr else b""
        rel = [(struct.unpack_from("<I", b, rptr + j * 10)[0], m(syms.get(struct.unpack_from("<I", b, rptr + j * 10 + 4)[0], "?")),
                struct.unpack_from("<H", b, rptr + j * 10 + 8)[0]) for j in range(nrel)]
        secs.append((sn, data, rel))
    return secs

H, N = sys.argv[1], sys.argv[2]
bad = ok = 0
for hp in sorted(glob.glob(H + "/**/*.obj", recursive=True)):
    rel = os.path.relpath(hp, H); np_ = os.path.join(N, rel)
    if not os.path.exists(np_): print("MISSING", rel); bad += 1; continue
    a, c = coff(hp), coff(np_)
    # string-literal / mangled-name data (e.g. RTTI or type names) may legitimately carry the class name: map it too
    norm = lambda s: [(n, m(d.decode("latin-1")).encode("latin-1"), r) for n, d, r in s]
    if norm(a) != norm(c):
        bad += 1; print("DIFF", rel)
        for (n1, d1, r1), (n2, d2, r2) in zip(norm(a), norm(c)):
            if (n1, d1, r1) != (n2, d2, r2): print("   ", n1, n2, "bytes" if d1 != d2 else "", "relocs" if r1 != r2 else "")
        if len(a) != len(c): print("    section count", len(a), len(c))
    else: ok += 1
print("equal", ok, "differ", bad)
