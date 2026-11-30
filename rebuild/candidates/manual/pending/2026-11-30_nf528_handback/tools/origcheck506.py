#!/usr/bin/env python3
"""origcheck506.py <batch...>: every batches/<b>/orig/rows/<a>.cpp and orig/tests/<a>_test.cpp equals the file the HEAD catalog names
(the working tree, read now); prints STALE lines (the row moved after gen: regenerate it) and a summary per batch."""
import os, re, sys, filecmp
R = "/home/user/FableDecomp"; W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
for b in sys.argv[1:]:
    B = f"{W}/batches/{b}"; bad = 0; n = 0
    for a in open(f"{B}/rows.txt").read().split():
        n += 1; kv = ent.get(a)
        if not kv: print("STALE", b, a, "not in catalog"); bad += 1; continue
        if not filecmp.cmp(f"{B}/orig/rows/{a}.cpp", f"{R}/rebuild/src/compiled/{kv['Source']}", shallow=False): print("STALE", b, a, "row"); bad += 1
        t = f"{B}/orig/tests/{a}_test.cpp"; ts = kv.get("TestSource", "")
        if ts and os.path.exists(f"{R}/rebuild/tests/{ts}"):
            if not os.path.exists(t) or not filecmp.cmp(t, f"{R}/rebuild/tests/{ts}", shallow=False): print("STALE", b, a, "test"); bad += 1
        elif os.path.exists(t): print("STALE", b, a, "test gone"); bad += 1
    print(b, "rows", n, "stale", bad)
