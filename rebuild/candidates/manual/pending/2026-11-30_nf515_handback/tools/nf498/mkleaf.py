#!/usr/bin/env python3
"""NF498 item 5: write <out>/rows/<addr>.cpp = the landed source plus one `// Leaf: <symbol>` comment line.
usage: mkleaf.py <out dir> <addr=symbol>...   (symbol = the graded object symbol, or for a toolchain_library stub the claim line's symbol)
The line goes after line 1 when line 1 is a comment (the row's description stays first), else before line 1. Nothing else changes."""
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv; sys.argv = [A[0]]
import ns498 as ns
ent = ns.landed_rows(); out = A[1]; os.makedirs(out + "/rows", exist_ok=True)
for kv in A[2:]:
    a, sym = kv.split("=", 1)
    src = open(ns.P("rebuild", "src", "compiled", ent[a]["Source"]), encoding="utf-8").read()
    assert not re.search(r"^// Leaf:", src, re.M), a
    lines = src.split("\n")
    k = 1 if lines[0].startswith("//") else 0
    new = "\n".join(lines[:k] + ["// Leaf: " + sym] + lines[k:])
    open(out + "/rows/%s.cpp" % a, "w", encoding="utf-8").write(new)
    print(a, ent[a]["Source"], sym)
