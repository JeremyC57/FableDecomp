#!/usr/bin/env python3
"""riprem511.py <obj> <leaf> <addr>: reloc_identity.check pairs (symbol, retail target) of one object's leaf, data included (addend
subtracted), as rgate507 computes them. Prints symbols and target addresses only (no bytes)."""
import sys
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline"); sys.dont_write_bytecode = True
import reloc_identity as RI, verify_and_land as V
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent)); import witness501 as WI
o, leaf, a = sys.argv[1:4]
retail = WI.row_spec(a)["retail"]
secs, syms = RI.coff_read(o); built = None
for s in syms.values():
    if s["name"] == leaf and s["sec"] > 0: built = secs[s["sec"] - 1]["data"][s["value"]:s["value"] + len(retail)]
hard, warn, pr = RI.check("/home/user/FableDecomp", V.OBJDUMP, o, leaf, a, retail, built=built)
for off, kind, sym, t in pr: print(f"{kind}\t{sym}\t{t:08x}")
print("hard", hard); print("warn", warn)
