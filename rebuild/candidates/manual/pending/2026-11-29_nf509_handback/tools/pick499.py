#!/usr/bin/env python3
"""NF499 pilot / batch pick (no compiles): <PRESCREEN.tsv> <n> <seed> <out targets.txt> [--exclude f1,f2] [--ready-only] [--by shape|verdict]
Seeded; at most one target per class (klass column; an empty klass uses the target's own scope); quota per group (default the shape
column) proportional to the group's share of the whole pool (largest remainders), so the pick mirrors the pool, holds included.
--ready-only draws from verdict READY rows only (scale batches); --exclude drops targets already picked by earlier batches."""
import sys, random, re, collections
A = sys.argv; pf, n, seed, outp = A[1], int(A[2]), int(A[3]), A[4]
by = A[A.index("--by") + 1] if "--by" in A else "shape"
excl = set()
if "--exclude" in A:
    for f in A[A.index("--exclude") + 1].split(","):
        excl |= set(open(f).read().split())
rows = [l.split("\t") for l in open(pf).read().splitlines()]
h = rows[0]; rows = [dict(zip(h, r)) for r in rows[1:]]
if "--ready-only" in A: rows = [r for r in rows if r["verdict"] == "READY"]
def cls(r):
    if r["klass"]: return r["klass"]
    m = re.match(r"^\?[^@]*@([^@]+)@", r["new"]); return m.group(1) if m else r["new"][:20]
pool = [r for r in rows if r["target"] not in excl]
key = (lambda r: r["verdict"] if by == "verdict" else r["shape"] if "--ready-only" not in A else r["route"])
grp = collections.defaultdict(list)
for r in pool: grp[key(r)].append(r)
tot = len(pool); quota = {g: n * len(v) / tot for g, v in grp.items()}
q = {g: int(x) for g, x in quota.items()}
for g in sorted(quota, key=lambda g: -(quota[g] - int(quota[g])))[: n - sum(q.values())]: q[g] += 1
rnd = random.Random(seed); used = set(); pick = []
for g in sorted(grp):
    c = grp[g][:]; rnd.shuffle(c); k = 0
    for r in c:
        if k >= q[g]: break
        if cls(r) in used: continue
        used.add(cls(r)); pick.append(r["target"]); k += 1
open(outp, "w").write("".join(t + "\n" for t in sorted(pick)))
print(len(pick), {g: q[g] for g in sorted(q)})
