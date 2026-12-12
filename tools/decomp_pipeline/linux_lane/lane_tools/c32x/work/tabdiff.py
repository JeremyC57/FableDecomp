#!/usr/bin/env python3
"""tabdiff.py <run>: for each row of an in-place run, the reloc_bindings lines witnessed by the row whose symbol the NEW plain object no
longer references (GONE: replace or delete them in TABLE_CHANGES.tsv) and the object's undefined externals the table does not hold at all
(NEW), each with the target the run's gates pairs give it ($A/work/g_<run>/pairs/<addr>.tsv) when there is one: pair GONE/NEW by hand
into `replace OLD -> NEW` (same target) or `add` lines. Compiler helpers (__imp_, _-prefixed C names, __fltused) are skipped."""
import sys, os, subprocess
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
r = sys.argv[1]; tab = E.table(); known = {t[0] for t in tab}
for a in E.rows_of(r):
    o = E.obj(f"{E.A}/x/rw_{r}/lvw_new_ns", a)
    if not o: print(a, "NO OBJ"); continue
    nm = [l.split() for l in subprocess.run(["llvm-nm", o], capture_output=True, text=True).stdout.splitlines()]
    syms = {l[-1] for l in nm if l}; und = {l[1] for l in nm if len(l) == 2 and l[0] == "U"}
    pf = f"{E.A}/work/g_{r}/pairs/{a}.tsv"
    pt = {l.split("\t")[0]: l.split("\t")[1] for l in open(pf).read().splitlines()[1:]} if os.path.exists(pf) else {}
    gone = [t for t in tab if len(t) > 2 and t[2] == a and t[0] not in syms]
    new = sorted(s for s in und if s not in known and not s.startswith(("__imp_", "_")) and s != "__fltused")
    if gone or new:
        print("==", a)
        for t in gone: print("  GONE", t[1], t[0])
        for s in new: print("  NEW ", pt.get(s, "????????"), s)
