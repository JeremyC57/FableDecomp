#!/usr/bin/env python3
"""tpcheck504.py <head.obj> <new.obj> <datum symbol> [<rec.json>] [--ref <precedent.obj> <its datum symbol>]: the R503-2 gates for a
template-static thunk owner (NF504 item 3b), read from the objects (no retail bytes printed):
  drectve   the .drectve token delta HEAD -> NEW; PASS only when it is exactly {+ /include:<datum>} (the datum's own PDB symbol)
  datum     the datum's section in NEW: name, size, characteristics, COMDAT selection (aux record); with --ref, the same for the precedent
            object's datum (0x01229400's form); PASS when name / size / characteristics / selection equal the precedent's
  gained    every external symbol NEW defines that HEAD does not: function COMDATs listed for pk (address from rec.json: a tracker address whose
            self or PDB spelling is the symbol, else NOADDR)"""
import sys, struct, json
def parse(p):
    d = open(p, "rb").read()
    ns = struct.unpack_from("<H", d, 2)[0]; psym, nsym = struct.unpack_from("<II", d, 8); oh = struct.unpack_from("<H", d, 16)[0]
    strt = d[psym + 18 * nsym:]
    def nm(raw):
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]; return strt[off:strt.index(b"\0", off)].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")
    secs = []
    for k in range(ns):
        o = 20 + oh + 40 * k; n = d[o:o + 8].rstrip(b"\0").decode("latin1")
        vs, va, rs, rp, rr, rl, nr, nl, ch = struct.unpack_from("<IIIIIIHHI", d, o + 8)
        secs.append(dict(name=n, size=rs, ch=ch, data=d[rp:rp + rs] if rp else b""))
    syms, i, sel = [], 0, {}
    while i < nsym:
        o = psym + 18 * i; val, sec, typ, scl, naux = struct.unpack_from("<IhHBB", d, o + 8); n = nm(d[o:o + 8])
        if scl == 3 and naux and sec > 0 and n == secs[sec - 1]["name"]:
            a = psym + 18 * (i + 1); ln = struct.unpack_from("<I", d, a)[0]; selc = d[a + 14]; sel[sec] = (ln, selc)
        syms.append((n, val, sec, typ, scl)); i += 1 + naux
    return secs, syms, sel
def drectve(secs):
    t = [s["data"].decode("latin1").split() for s in secs if s["name"] == ".drectve"]; return t[0] if t else []
def datum(p, sym):
    secs, syms, sel = parse(p)
    for n, val, sec, typ, scl in syms:
        if n == sym and sec > 0:
            s = secs[sec - 1]; return dict(section=s["name"], size=s["size"], ch="0x%08x" % s["ch"], comdat_sel=sel.get(sec, (None, None))[1], value=val)
    return None
a = sys.argv[1:]; ref = None
if "--ref" in a: i = a.index("--ref"); ref = (a[i + 1], a[i + 2]); a = a[:i]
h, n, sym = a[:3]; rec = json.load(open(a[3])) if len(a) > 3 else {}
hs, hy, _ = parse(h); ns_, ny, _ = parse(n)
dh, dn = drectve(hs), drectve(ns_)
plus, minus = sorted(set(dn) - set(dh)), sorted(set(dh) - set(dn))
ok = (not minus) and plus == ["/include:" + sym]
print("drectve", "PASS" if ok or dh == dn else "FAIL", "+", plus, "-", minus)
dd = datum(n, sym); print("datum NEW", dd)
if ref:
    dr = datum(*ref); print("datum REF", dr)
    k = ("section", "size", "ch", "comdat_sel")
    print("datum_form", "PASS" if dd and dr and all(dd[x] == dr[x] for x in k) else "FAIL")
defh = {x[0] for x in hy if x[4] == 2 and x[2] > 0}; defn = {x[0] for x in ny if x[4] == 2 and x[2] > 0}
by = {}
for t, r in rec.items():
    for s in (r.get("self_leaf"), r.get("pdb_spelling")):
        if s: by.setdefault(s, set()).add(t)
for s in sorted(defn - defh):
    fn = any(x[0] == s and x[3] == 0x20 for x in ny)
    print("gained", "FUNC" if fn else "DATA", s, ",".join(sorted(by.get(s, []))) or "NOADDR")
