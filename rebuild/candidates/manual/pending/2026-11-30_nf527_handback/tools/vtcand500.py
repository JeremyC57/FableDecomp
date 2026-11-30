#!/usr/bin/env python3
"""vtcand500.py <rec.json> <out spec.tsv>: the constructor-adjacent deleting-destructor targets (NF499 VTABLE_UNIT neighbour class 1):
a tracker rtti_identified address whose RTTI name is ??_G / ??_E of class X and whose retail catalog predecessor is labelled X::X (the
class's constructor). One spec line per target: class, owner (the predecessor), ddtor. Prints the count and the label of every skip."""
import sys, json, re, collections
R = "/home/user/FableDecomp"
rec = json.load(open(sys.argv[1]))
cat = []
for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t", 2)
    if len(f) > 1: cat.append((int(f[0], 16), f[0].lower(), f[1]))
cat.sort(); idx = {a: i for i, (_, a, _) in enumerate(cat)}
out, c = [], collections.Counter()
for t, r in sorted(rec.items()):
    rn = r.get("rtti", "")
    if r.get("status") != "rtti_identified" or rn[:4] not in ("??_G", "??_E"): continue
    m = re.match(r"^\?\?_[GE]([A-Za-z_]\w*)@@UAEPAXI@Z$", rn)
    if not m: c["not a global-class ??_GX@@UAEPAXI@Z"] += 1; continue
    X = m.group(1); i = idx.get(t)
    if i is None or i == 0: c["not in the catalog"] += 1; continue
    prev = cat[i - 1]
    if re.match(r"^(?:[\w:]*::)?" + X + "::" + X + r"$", prev[2].strip()) or prev[2].strip() == f"{X}::{X}": out.append((X, prev[1], t)); c["ctor-adjacent"] += 1
    else: c["other neighbour"] += 1
open(sys.argv[2], "w").write("".join("\t".join(x) + "\n" for x in out))
print(dict(c))
