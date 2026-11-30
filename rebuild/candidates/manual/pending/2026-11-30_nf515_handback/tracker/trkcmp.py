#!/usr/bin/env python3
"""trkcmp.py <rec_a.json> <rec_b.json>: per-address status changes between two tracker dumps (counts, then each address)."""
import json, sys, collections
a = json.load(open(sys.argv[1])); b = json.load(open(sys.argv[2]))
A = {k: v.get("status") for k, v in a.items()}; B = {k: v.get("status") for k, v in b.items()}
ch = collections.Counter((A.get(k), B.get(k)) for k in set(A) | set(B) if A.get(k) != B.get(k))
print("status changes:", dict(ch))
for k in sorted(set(A) | set(B)):
    if A.get(k) != B.get(k): print("  ", k, A.get(k), "->", B.get(k))
