#!/usr/bin/env python3
"""trkcmp.py <before status dir> <after status dir>: per-address tracker compare of two naming_status.py --out runs (OPEN.tsv).
Prints the addresses that became a split (new splits) and the ones that stopped being one (closed). The landing gate is `new splits []`,
except a split a batch's own hand table lines surface on purpose (R495-2)."""
import sys
def st(d):
    L = open(d + "/OPEN.tsv", encoding="utf-8").read().splitlines(); h = L[0].split("\t"); si = h.index("status")
    return {l.split("\t")[0]: l.split("\t")[si] for l in L[1:]}
a, b = st(sys.argv[1]), st(sys.argv[2])
print("new splits", [k for k, v in b.items() if v.startswith("split") and not a.get(k, "").startswith("split")])
print("closed", [k for k, v in a.items() if v.startswith("split") and not b.get(k, "").startswith("split")])
