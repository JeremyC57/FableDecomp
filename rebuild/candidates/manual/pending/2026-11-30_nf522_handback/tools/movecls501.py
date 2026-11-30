#!/usr/bin/env python3
"""movecls501.py <pre rec.json> <dry rec.json> <HAND_TABLE_CHANGES.tsv...>: classify every tracker move of a table-only dry run.
  close            an open status -> agree_pdb / agree_std / agree_descriptive
  surfaced_split   a done status (agree_*) -> split_* / standin / rtti_* at a TARGET of a batch line (the table hid it: a real defect)
  more_spellings   split_* -> split_* at a target (one more spelling at an address already split)
  target_other     any other move at a target
  witness_move     a move at a WITNESS of a batch line (R498-2 reads datums by witness)
  other            a move at an address no line names (must be 0)"""
import sys, json, collections
pre, dry = json.load(open(sys.argv[1])), json.load(open(sys.argv[2]))
tg, wt = set(), set()
for p in sys.argv[3:]:
    for l in open(p).read().splitlines()[1:]:
        f = l.split("\t")
        if len(f) > 3: tg.add(f[2].lower()); wt.add(f[3].lower())
DONE = ("agree_pdb", "agree_std", "agree_descriptive")
c = collections.Counter(); lines = []
for k in sorted(set(pre) | set(dry)):
    a, b = pre.get(k, {}).get("status"), dry.get(k, {}).get("status")
    if a == b: continue
    if b in DONE and a not in DONE: kind = "close"
    elif k in tg and a in DONE + ("agree_unverified",) and b not in DONE: kind = "surfaced_split"
    elif k in tg and (a or "").startswith("split") and (b or "").startswith("split"): kind = "more_spellings"
    elif k in tg: kind = "target_other"
    elif k in wt: kind = "witness_move"
    else: kind = "other"
    c[(kind, a, b)] += 1; lines.append("%s\t%s\t%s\t%s" % (kind, k, a, b))
for x, v in sorted(c.items(), key=lambda kv: str(kv[0])): print(v, *x)
print("\n".join(lines))
