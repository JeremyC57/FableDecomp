#!/usr/bin/env python3
"""NF498 item 8: classify the split_pdb_multi addresses by pattern.  usage: multi498.py <multi.json> <out.json>"""
import json, re, sys, collections
rows = json.load(open(sys.argv[1])); out = []
def head(x):
    m = re.match(r"^(\?\?\$\w+|\?\?_?[0-9A-Z]|\?\w+)", x); return m.group(1) if m else x
for t, e, fw, n, ps in rows:
    p = ps.split(" | ")
    if all(not x.startswith("?") for x in p): k = "P5"
    elif any("?$CArray@" in x for x in p) and any("?$vector@" in x for x in p) and len({head(x) for x in p}) == 1: k = "P1"
    else:
        hs = {head(x) for x in p}
        tm = [re.search(r"\?\$(\w+)@", x) for x in p]
        if len(hs) == 1 and all(tm) and len({m.group(1) for m in tm}) == 1: k = "P2"
        elif len(hs) == 1: k = "P4"
        else: k = "P3"
    out.append((t, k, ps))
json.dump(out, open(sys.argv[2], "w"))
c = collections.Counter(k for _, k, _ in out); print(dict(sorted(c.items())))
for t, k, ps in out: print(t, k, ps[:180])
