#!/usr/bin/env python3
"""refs507.py <tag> <rows.txt> <syms.txt> <out REFS.tsv> (NF507): ref_scan-form REFS.tsv (symbol, status, addresses, locked_not_compiled)
from the cen507 class-scoped census cache: a row is a hit when its object names the exact symbol (DEF or UND). status REFS / NONE, or
NOT_COMPILED when any census row has no cached object. Also prints the DEF / UND split per symbol."""
import os, sys, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tag, lst, syms, out = sys.argv[1:5]
ss = [l.split("\t")[0] for l in open(syms).read().splitlines() if l.strip()]
pat = f"{W}/work/cen_{tag}_pat.txt"; open(pat, "w").write("\n".join(ss) + "\n")
subprocess.run(["python3", f"{W}/tools/cen507.py", tag, lst, "--read", pat], capture_output=True, text=True)
hits = [l.split("\t") for l in open(f"{W}/work/cen_{tag}/HITS.tsv").read().splitlines()[1:]]
miss = open(f"{W}/work/cen_{tag}/NOT_COMPILED.txt").read().split()
with open(out, "w") as o:
    o.write("symbol\tstatus\taddresses\tlocked_not_compiled\n")
    for s in ss:
        h = sorted({x[0] for x in hits if x[2] == s})
        st = "NOT_COMPILED" if miss else ("REFS" if h else "NONE")
        o.write(f"{s}\t{st}\t{','.join(h)}\t\n")
        print(s, st, "DEF:", ",".join(sorted({x[0] for x in hits if x[2] == s and x[1] == "DEF"})), "UND:", ",".join(sorted({x[0] for x in hits if x[2] == s and x[1] == "UND"})))
print("rows", len(open(lst).read().split()), "not compiled", len(miss), ",".join(miss[:10]))
