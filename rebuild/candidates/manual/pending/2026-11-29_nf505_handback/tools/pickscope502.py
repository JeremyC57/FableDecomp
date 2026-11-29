#!/usr/bin/env python3
"""pickscope502.py <SCOPE_SHAPE.tsv> <n> <seed> <out.txt>: seeded pilot over the whole scope pool (holds included), quota per pool
proportional to its size, one target per class (innermost PDB class) first."""
import sys, csv, random, re, collections
rows = list(csv.DictReader(open(sys.argv[1]), delimiter="\t")); n = int(sys.argv[2]); rnd = random.Random(int(sys.argv[3]))
def cls(s):
    m = re.match(r"^\?\??[0-9A-Z_]?(?:\w+@)?(\w+)@", s); return m.group(1) if m else s
by = collections.defaultdict(list)
for r in rows: by[r["pool"]].append(r)
quota = {p: round(n * len(v) / len(rows)) for p, v in by.items()}
while sum(quota.values()) != n: k = max(quota, key=lambda p: len(by[p]) / max(quota[p], 1)) if sum(quota.values()) < n else max(quota, key=quota.get); quota[k] += 1 if sum(quota.values()) < n else -1
pick = []
for p, v in sorted(by.items()):
    rnd.shuffle(v); seen = set(); first = [r for r in v if not (cls(r["new"]) in seen or seen.add(cls(r["new"])))]
    rest = [r for r in v if r not in first]
    pick += [r["target"] for r in (first + rest)[:quota[p]]]
open(sys.argv[4], "w").write("".join(t + "\n" for t in sorted(pick)))
print(quota, len(pick))
