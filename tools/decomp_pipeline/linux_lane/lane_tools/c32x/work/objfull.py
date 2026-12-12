#!/usr/bin/env python3
"""objfull.py <old.obj> <new.obj>: whole-object compare (a header edit that must change nothing). Per section in order: name, raw bytes
(.debug$* and .drectve skipped: paths), relocation offsets / types / target names; then the symbol table in order (name, section, value,
class). Prints `bytes SAME|DIFF` and `names SAME|DIFF`, then one `name <old> -> <new>` line per symbol whose spelling changed (the same
table slot), and `extra` lines for any other difference. Exit 0 when both are SAME."""
import sys; sys.dont_write_bytecode = True
import os, struct
# load(): objcmp.py's COFF reader (copied: objcmp runs its main on import)
def load(path):
    d = open(path, "rb").read()
    nsec = struct.unpack_from("<H", d, 2)[0]; symp, nsym = struct.unpack_from("<II", d, 8); oh = struct.unpack_from("<H", d, 16)[0]
    secs = []
    for i in range(nsec):
        h = 20 + oh + 40 * i
        rsz, rptr, relp = struct.unpack_from("<III", d, h + 16); nrel = struct.unpack_from("<H", d, h + 32)[0]
        ch = struct.unpack_from("<I", d, h + 36)[0]
        secs.append(dict(raw=d[rptr:rptr + rsz] if rptr else b"", relp=relp, nrel=nrel, code=bool(ch & 0x20)))
    strt = symp + nsym * 18; syms = {}; i = 0
    while i < nsym:
        e = d[symp + i * 18:symp + i * 18 + 18]; nm = e[:8]
        name = d[strt + struct.unpack_from("<I", nm, 4)[0]:].split(b"\0")[0].decode("latin1") if nm[:4] == b"\0\0\0\0" else nm.rstrip(b"\0").decode("latin1")
        val, sec, typ, cls, naux = struct.unpack_from("<IhHBB", e, 8)
        syms[i] = dict(name=name, sec=sec, value=val, cls=cls, typ=typ); i += 1 + naux
    for s in secs:
        s["rel"] = []
        for k in range(s["nrel"]):
            va, si, ty = struct.unpack_from("<IIH", d, s["relp"] + 10 * k)
            s["rel"].append((va, ty, syms.get(si, {}).get("name", "?")))
    return secs, syms


def secnames(p):
    d = open(p, "rb").read(); n = struct.unpack_from("<H", d, 2)[0]; oh = struct.unpack_from("<H", d, 16)[0]
    return [d[20 + oh + 40 * i:20 + oh + 40 * i + 8].rstrip(b"\0").decode("latin1") for i in range(n)]
o, n = sys.argv[1:3]
(so, yo), (sn, yn) = load(o), load(n); no, nn = secnames(o), secnames(n)
bytes_ok = True; names_ok = True; extra = []; ren = {}
if len(so) != len(sn): bytes_ok = False; extra.append(f"section count {len(so)} -> {len(sn)}")
for i, (a, b) in enumerate(zip(so, sn)):
    if no[i] != nn[i]: bytes_ok = False; extra.append(f"section {i + 1} name {no[i]} -> {nn[i]}"); continue
    if no[i].startswith(".debug$") or no[i] == ".drectve": continue
    if a["raw"] != b["raw"]: bytes_ok = False; extra.append(f"section {i + 1} {no[i]} bytes differ ({len(a['raw'])} -> {len(b['raw'])} B)")
    if len(a["rel"]) != len(b["rel"]): bytes_ok = False; extra.append(f"section {i + 1} reloc count {len(a['rel'])} -> {len(b['rel'])}"); continue
    for (va, ta, sa), (vb, tb, sb) in zip(a["rel"], b["rel"]):
        if (va, ta) != (vb, tb): bytes_ok = False; extra.append(f"section {i + 1} reloc {va:#x}/{ta} -> {vb:#x}/{tb}")
        elif sa != sb: names_ok = False; ren[sa] = sb
ko, kn = sorted(yo), sorted(yn)
if len(ko) != len(kn): names_ok = False; extra.append(f"symbol count {len(ko)} -> {len(kn)}")
for i, j in zip(ko, kn):
    a, b = yo[i], yn[j]
    if (a["sec"], a["value"], a["cls"], a["typ"]) != (b["sec"], b["value"], b["cls"], b["typ"]): extra.append(f"symbol slot {i} {a['name']} attrs differ"); names_ok = False
    if a["name"] != b["name"]: names_ok = False; ren[a["name"]] = b["name"]
print(f"bytes {'SAME' if bytes_ok else 'DIFF'}\tnames {'SAME' if names_ok else 'DIFF'}")
for k, v in sorted(ren.items()): print(f"name\t{k}\t->\t{v}")
for e in extra: print("extra\t" + e)
sys.exit(0 if bytes_ok and names_ok else 1)
