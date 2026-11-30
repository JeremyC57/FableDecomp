#!/usr/bin/env python3
"""objeq.py <A.obj> <B.obj>: NF498 objgate. Compares every non-debug COFF section of two objects in order: name, characteristics,
raw data (sha1 only), relocations (offset, type, target symbol NAME), plus the external symbol table (name, section key, value,
class) and the .drectve text. Prints ALL_EQ or the first differences. No bytes are printed."""
import sys, struct, hashlib
def load(p):
    d = open(p, "rb").read()
    mach, nsec, ts, psym, nsym, opt, ch = struct.unpack_from("<HHIIIHH", d, 0)
    strt = psym + 18 * nsym
    def nm(raw):
        if raw[:4] == b"\0\0\0\0":
            o = struct.unpack_from("<I", raw, 4)[0]; e = d.index(b"\0", strt + o); return d[strt + o:e].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")
    syms = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; raw = d[o:o + 8]; v, sec, t, scl, na = struct.unpack_from("<IhHBB", d, o + 8)
        syms[i] = (nm(raw), v, sec, t, scl); i += 1 + na
    secs = []
    for k in range(nsec):
        o = 20 + opt + 40 * k; raw = d[o:o + 8]
        name = raw.rstrip(b"\0").decode("latin1")
        if name.startswith("/"): e = d.index(b"\0", strt + int(name[1:])); name = d[strt + int(name[1:]):e].decode("latin1")
        vs, va, sz, pr, prel, pln, nrel, nln, c = struct.unpack_from("<IIIIIIHHI", d, o + 8)
        data = d[pr:pr + sz] if pr and not (c & 0x80) else b""
        rel = []
        for r in range(nrel):
            ro, si, ty = struct.unpack_from("<IIH", d, prel + 10 * r); rel.append((ro, ty, syms.get(si, ("?",))[0]))
        secs.append(dict(name=name, ch=c, sha=hashlib.sha1(data).hexdigest(), size=sz, rel=rel,
                         drectve=data.decode("latin1") if name == ".drectve" else None))
    ext = sorted((n, (secs[s - 1]["name"] if s > 0 else s), v, scl) for n, v, s, t, scl in syms.values()
                 if scl == 2 and not (s > 0 and secs[s - 1]["name"].startswith(".debug")))
    return [s for s in secs if not s["name"].startswith(".debug")], ext
a, ea = load(sys.argv[1]); b, eb = load(sys.argv[2]); diff = []
if len(a) != len(b): diff.append("section count %d v %d" % (len(a), len(b)))
for i, (x, y) in enumerate(zip(a, b)):
    for k in ("name", "ch", "size", "sha", "rel", "drectve"):
        if x[k] != y[k]: diff.append("sec %d %s: %s differs" % (i + 1, x["name"], k))
if ea != eb: diff.append("external symbols differ: -%s +%s" % (sorted(set(ea) - set(eb))[:3], sorted(set(eb) - set(ea))[:3]))
print("ALL_EQ" if not diff else "NEQ " + "; ".join(diff[:6]))
