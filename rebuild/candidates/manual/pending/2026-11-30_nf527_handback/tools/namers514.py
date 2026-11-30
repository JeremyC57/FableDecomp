#!/usr/bin/env python3
"""namers514.py <out.tsv> <word...>: every rebuild/src file whose text names a word (whole word), mapped to its catalog address
(build_candidates.ps1 Source). Non-row files are listed with address '-'."""
import os, re, sys
R = "/home/user/FableDecomp/rebuild"; out = sys.argv[1]; words = sys.argv[2:]
cat = open(R + "/build_candidates.ps1", encoding="utf-8", errors="replace").read()
src2a = {}
for m in re.finditer(r"Address = '([0-9a-fA-F]{8})'\s+Module = '[^']*'\s+Source = '([^']+)'", cat): src2a[m.group(2)] = m.group(1).lower()
pat = re.compile(r"\b(" + "|".join(map(re.escape, words)) + r")\b")
rows = []
for dp, dn, fn in os.walk(R + "/src"):
    for f in fn:
        p = os.path.join(dp, f)
        if not f.endswith((".cpp", ".c", ".h")): continue
        t = open(p, encoding="utf-8", errors="replace").read()
        hits = sorted(set(pat.findall(t)))
        if not hits: continue
        rel = os.path.relpath(p, R + "/src/compiled") if "/src/compiled/" in p else os.path.relpath(p, R)
        rows.append((src2a.get(rel, "-"), rel, ",".join(hits)))
with open(out, "w") as o:
    o.write("address\tsource\twords\n")
    for r in sorted(rows): o.write("\t".join(r) + "\n")
print(len(rows), "files;", sum(1 for r in rows if r[0] != "-"), "rows")
