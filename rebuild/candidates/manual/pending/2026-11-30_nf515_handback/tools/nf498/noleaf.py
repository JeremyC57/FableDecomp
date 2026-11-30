#!/usr/bin/env python3
"""NF498: list landed rows whose own Leaf is not a usable full spelling after the measurement pass (tracker `unmeasured` counter)."""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv=[sys.argv[0]]
import ns498 as ns
ent = ns.landed_rows()
by = ns.table_spellings(open(ns.P("rebuild","oracles","reloc_bindings.tsv"),encoding="utf-8",errors="replace").read())
meas = {}
for r in ns.read_tsv(ns.P("rebuild","oracles","self_symbols.tsv"))[1:]:
    if len(r)>2: meas[r[0].lower()] = r
for t in sorted(ent):
    sp={}
    for s,c in by.get(t,{}).items(): sp.setdefault(ns.norm(s),set()).update(c)
    lf = ns.leaf_of(ent[t]["Source"])
    sl, how = ns.resolve_leaf(lf, sp)
    m = meas.get(t)
    ok = m and m[1] and m[2] in ("MATCH","RELOCATION_MATCH")
    if how != "full" and not ok:
        print("\t".join([t, how, lf, ent[t]["Source"], "|".join(m[1:3]) if m else "-", str(len(sp))]))
