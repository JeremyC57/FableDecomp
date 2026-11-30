#!/usr/bin/env python3
"""ri518.py <objdir> <addr>...: reloc_identity.check (absolute) on each landed row's object (<objdir>/xx/yy/<a>/<a>.obj) at its own
// Leaf (witness501.row_spec: retail span + leaf); prints every (symbol -> retail target) pair and the hard-error count. No bytes printed."""
import sys, re
from pathlib import Path
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline"); sys.path.insert(0, str(Path(__file__).resolve().parent))
import reloc_identity as RI, verify_and_land as V, witness501 as WI
od = sys.argv[1]
for a in sys.argv[2:]:
    sp = WI.row_spec(a); retail = sp["retail"]; obj = Path(od) / a[:2] / a[2:4] / a / (a + ".obj")
    leaf = sp["leaf"]
    secs, syms = RI.coff_read(obj); built = None
    for s in syms.values():
        if s["name"] == leaf and s["sec"] > 0: built = secs[s["sec"] - 1]["data"][s["value"]:s["value"] + len(retail)]
    hard, warn, pr = RI.check("/home/user/FableDecomp", V.OBJDUMP, obj, leaf, a, retail, built=built)
    print(a, "leaf", leaf, "hard", len(hard), "warn", len(warn))
    for o, k, s, t in pr: print("  %s %s -> %08x" % (k, s, t))
