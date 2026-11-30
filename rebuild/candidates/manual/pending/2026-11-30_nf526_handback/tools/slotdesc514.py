#!/usr/bin/env python3
"""slotdesc514.py <addr...>: RHP7-10 check: every vftable holding <addr> holds it at one slot index, and every holding class is
CCreatureActionBase or descends from it (ghidra_out/rtti_bases.tsv 'all' column). Counts only."""
import csv, sys
R = "/home/user/FableDecomp"
bases = {r["class"]: r["all"] for r in csv.DictReader(open(R + "/ghidra_out/rtti_bases.tsv"), delimiter="\t")}
rows = list(csv.DictReader(open(R + "/rebuild/manifest/rtti-vtables-full.tsv"), delimiter="\t"))
for a in sys.argv[1:]:
    h = [r for r in rows if r["func_va"].lower() == a.lower()]
    slots = sorted({r["slot"] for r in h}); cls = {r["class"] for r in h}
    bad = [c for c in cls if c != "CCreatureActionBase" and "CCreatureActionBase" not in bases.get(c, "")]
    print(f"{a}\tvftables {len(h)}\tslots {','.join(slots)}\tclasses {len(cls)}\tnot_descended {len(bad)} {' '.join(sorted(bad)[:5])}")
