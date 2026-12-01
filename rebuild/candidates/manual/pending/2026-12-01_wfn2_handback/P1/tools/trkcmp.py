#!/usr/bin/env python3
"""trkcmp.py <coord_base.json> <my_base.json> <unit.json>: sandbox base v coordinator base (expect 0), then base v unit per address
(status, spelling counts, changed fields), status totals before / after, and NEW_SPLIT (split status where base had none, or more spellings)."""
import json, sys, collections
B, b, u = [json.load(open(p)) for p in sys.argv[1:4]]
def n(r): return len(r.get("spellings") or [])
print("coord_base v my_base diffs", sum(1 for k in set(B) | set(b) if B.get(k) != b.get(k)))
d = sorted(k for k in set(b) | set(u) if b.get(k) != u.get(k)); print("my_base v unit diffs", len(d)); ns = 0
for k in d:
    X, Y = b.get(k, {}), u.get(k, {}); sx, sy = X.get("status"), Y.get("status")
    new_split = sy and sy.startswith("split") and (not (sx or "").startswith("split") or n(Y) > n(X)); ns += bool(new_split)
    print("  %s %s -> %s | spellings %d -> %d | %s%s" % (k, sx, sy, n(X), n(Y), ",".join(sorted(f for f in set(X) | set(Y) if X.get(f) != Y.get(f))), " NEW_SPLIT" if new_split else ""))
cb = collections.Counter(r.get("status") for r in b.values()); cu = collections.Counter(r.get("status") for r in u.values())
print("status totals changed:", {s: "%d -> %d" % (cb[s], cu[s]) for s in sorted(set(cb) | set(cu)) if cb[s] != cu[s]})
print("NEW_SPLIT", ns)
