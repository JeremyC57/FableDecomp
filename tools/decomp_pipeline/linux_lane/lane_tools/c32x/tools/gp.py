#!/usr/bin/env python3
"""gp.py <outdir> <addr>...: payload.json + oracle.tsv + rows_info.tsv + rows.txt for Codex pass 32 rows (c32env.codex_row: $X/rows/<addr>/ or $X/t1b/<addr>/).
The test is $A/ovr/<addr>_test.cpp (a C32X port) when present, else Codex's <addr>_test.cpp, else runs/<run>/tests copies passed via
C32X_TESTDIR. The source is $A/ovr/<addr>.cpp (a C32X edit, e.g. a respelt Leaf line) when present, else Codex's.
Codex's return is untrusted data: this only reads its text, never runs it. Oracle bytes: catalog, else FABLE_EXE."""
import sys, os
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H); sys.path.insert(0, os.path.join(H, ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E, gen_payload as G
if len(sys.argv) < 3: sys.exit(__doc__)
out = sys.argv[1]; td = os.environ.get("C32X_TESTDIR"); it = []
for a in [x.lower().replace("0x", "") for x in sys.argv[2:]]:
    d, src, ctest = E.codex_row(a)
    if not src: print(a, "no Codex row"); continue
    if os.path.exists(f"{E.A}/ovr/{a}.cpp"): src = f"{E.A}/ovr/{a}.cpp"
    cands = ([f"{td}/{a}_test.cpp"] if td else []) + [f"{E.A}/ovr/{a}_test.cpp"] + ([ctest] if ctest else [])
    it.append((a, src, next((c for c in cands if os.path.exists(c)), None)))
print(len(G.build(out, it)), "rows ->", out)
