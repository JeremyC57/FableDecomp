#!/usr/bin/env python3
"""trkcmp498.py <before rec.json> <after rec.json>: per-address tracker status moves (before -> after), new splits listed."""
import sys, json, collections
a = json.load(open(sys.argv[1])); b = json.load(open(sys.argv[2]))
mv = collections.Counter(); rows = []
for t in sorted(set(a) | set(b)):
    x = a.get(t, {}).get("status", "-"); y = b.get(t, {}).get("status", "-")
    if x != y:
        mv[(x, y)] += 1; rows.append((t, x, y, (b.get(t) or {}).get("spellings", "")[:200]))
for k, n in sorted(mv.items(), key=lambda kv: -kv[1]): print("%-18s -> %-18s %d" % (k[0], k[1], n))
SPL = ("split_fixable", "split_unknown", "split_pdb_multi")
new = [r for r in rows if r[2] in SPL and r[1] not in SPL]
print("new splits:", len(new))
for r in rows:
    if r[2] not in ("agree_std", "agree_pdb"): print("  ", "\t".join(r))
