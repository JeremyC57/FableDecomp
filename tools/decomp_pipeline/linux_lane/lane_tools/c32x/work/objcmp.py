#!/usr/bin/env python3
"""objcmp.py <old.obj> <new.obj> [old_sym [new_sym]]: compare one function between two objects without an oracle (an in-place
respell against HEAD's own object). Default symbols: the only external code symbol whose section differs in name only, else the
`// Leaf:` of nothing -- pass them when the objects define several functions.
Prints: SAME (bytes and relocation kinds/offsets equal; only the target symbol NAMES may differ) or DIFF with the first differing
offsets, the section sizes, and a `rename` line per relocation target whose spelling changed (old -> new), so a respell's
intended renames can be checked one by one. Exit 0 on SAME, 1 on DIFF, 2 on usage / missing symbol."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import struct, sys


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


def func(path, want):
    secs, syms = load(path)
    cands = [s for s in syms.values() if s["cls"] == 2 and s["sec"] > 0 and secs[s["sec"] - 1]["code"]]
    if want: cands = [s for s in cands if s["name"] == want]
    if len(cands) != 1:
        sys.exit(f"{path}: {len(cands)} candidate code symbols{' named ' + want if want else ''}: " + " ".join(s["name"] for s in cands[:8]))
    s = cands[0]; sc = secs[s["sec"] - 1]
    return s["name"], sc["raw"], sc["rel"]


if len(sys.argv) < 3: sys.exit(__doc__)
on, ob, orl = func(sys.argv[1], sys.argv[3] if len(sys.argv) > 3 else None)
nn, nb, nrl = func(sys.argv[2], sys.argv[4] if len(sys.argv) > 4 else (sys.argv[3] if len(sys.argv) > 3 else None))
diffs = [i for i in range(min(len(ob), len(nb))) if ob[i] != nb[i]]
kinds_same = [(a, b) for a, b, _ in orl] == [(a, b) for a, b, _ in nrl]
same = len(ob) == len(nb) and not diffs and kinds_same
print(("SAME" if same else "DIFF") + f"  old {on} {len(ob)} B {len(orl)} relocs | new {nn} {len(nb)} B {len(nrl)} relocs")
if diffs: print("  first differing offsets:", " ".join(hex(i) for i in diffs[:12]))
if not kinds_same: print("  relocation offsets/kinds differ")
ren = {}
for (a, _, x), (b, _, y) in zip(orl, nrl):
    if x != y: ren.setdefault((x, y), []).append(hex(a))
for (x, y), offs in ren.items(): print(f"  rename {x} -> {y}  at {' '.join(offs[:6])}")
sys.exit(0 if same else 1)
