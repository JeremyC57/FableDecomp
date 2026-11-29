#!/usr/bin/env python3
"""anchor_witness.py <obj work dir> <einit_anchors.tsv>: the coordinator's admission check for einit_anchors.tsv lines (R502-4).
For each `I` line, the row's compiled object must define exactly one file-static datum (storage class 3, type 0, defined, not a section,
not a compiler `$` / `@` symbol), and that datum must be the line's datum_symbol. A row with a second file-static datum names two
objects, so one PDB proc cannot anchor it: FAIL. Prints one verdict per line, then a summary."""
import sys, os, glob, subprocess, re
wd, lst = sys.argv[1], sys.argv[2]
bad = 0; n = 0
for l in open(lst, encoding="utf-8").read().splitlines()[1:]:
    x = l.split("\t")
    if len(x) < 7 or x[1] != "I": continue
    a, want = x[0].lower(), x[5].strip(); n += 1
    o = glob.glob(f"{wd}/**/{a}.obj", recursive=True)
    if not o: print(a, "FAIL no object"); bad += 1; continue
    t = subprocess.run(["objdump", "-t", o[0]], capture_output=True, text=True).stdout
    st = sorted({ln.split()[-1] for ln in t.splitlines()
                 if re.search(r"\(scl +3\)", ln) and re.search(r"\(ty +0\)", ln) and "(sec  0)" not in ln and "(sec" in ln
                 and not ln.split()[-1].startswith((".", "$", "@", "_$"))})
    ok = st == [want]
    bad += not ok
    print(a, "PASS" if ok else "FAIL", "file-static=" + ",".join(st), "want=" + want)
print(f"{n} lines, {n - bad} PASS, {bad} FAIL")
sys.exit(1 if bad else 0)
