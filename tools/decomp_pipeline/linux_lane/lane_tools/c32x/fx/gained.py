#!/usr/bin/env python3
"""gained.py <new pk tsv> [<head pk tsv>]: land_check stage_pk's R524-1 / NF532-4 gained-copy test.
Copies the new object has over HEAD's (by symbol; no HEAD file = every copy is gained). HOLD = not EQ and (reach y or leafref y), or
not EQ at a table address; NOTE = other non-EQ gained copies. Each HOLD needs a cited waiver (work/comdat.py: equal selection, size and
sha1 with the definer's object) or a DEBT line. Prints `# gained holds: <n>` last."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys
def rows(p):
    try: return [l.split("\t") for l in open(p).read().splitlines() if not l.startswith("#") and l.count("\t") >= 9]
    except FileNotFoundError: return []
new = rows(sys.argv[1]); hs = {f[9] for f in rows(sys.argv[2])} if len(sys.argv) > 2 else set()
n = 0
for f in new:
    if f[9] in hs or f[0] == "EQ": continue
    if f[8] == "y" or f[7] == "y": k = "HOLD reach/leafref"
    elif f[2] not in ("-", ""): k = "HOLD table-address"
    else: k = "NOTE"
    n += k.startswith("HOLD"); print(k, "\t".join(f[:10]), sep="\t")
print(f"# gained holds: {n}")
