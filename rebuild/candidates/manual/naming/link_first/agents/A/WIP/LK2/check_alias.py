#!/usr/bin/env python3
"""check_alias.py <source root> <rows.tsv> <census cache> <names_alias.tsv> [--break N]
The aliases of gen_alias.py against the census of the rows, a second reading of the same retail bytes by other code: for each landed
row the pairs (name in the row's object, address retail holds there), made when the row was graded (<cache>/<row>.<sha1 of the
source>.tsv). Every pair of an aliased name must give the alias's address. Exit 1 when one does not. Thin rows (exception funclets
that only include their parent) are left out: their cache key does not change when the parent does, so a pair can be old.
--break N shifts the address of the first N checked aliases by one row, to see that the check notices (must exit 1)."""
import collections
import hashlib
import os
import re
import sys


def main(argv):
    n = 0
    if "--break" in argv:
        i = argv.index("--break")
        n = int(argv[i + 1])
        del argv[i:i + 2]
    root, rowsp, cache, names = argv
    thin = {q[0] for q in (l.split("\t") for l in open(rowsp).read().splitlines()[1:]) if q[1] == "thin"}
    al = {q[0]: q[3] for q in (l.split("\t") for l in open(names, encoding="utf-8").read().splitlines()[1:]) if q[2] == "alias"}
    have = collections.defaultdict(set)
    for f in os.listdir(cache):
        if f.endswith(".tsv"):
            have[f[:8]].add(f[9:-4])
    pairs, stale = collections.defaultdict(collections.Counter), 0
    ps = open(f"{root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
    for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
        if "Address" not in kv:
            continue
        a = kv["Address"].lower()
        if a in thin:
            continue
        h = hashlib.sha1(open(f"{root}/rebuild/src/compiled/{kv['Source']}", "rb").read()).hexdigest()
        if h not in have[a]:
            stale += 1
            continue
        for x in open(f"{cache}/{a}.{h}.tsv", encoding="utf-8").read().splitlines()[1:]:
            s, t = x.split("\t")
            if s in al:
                pairs[s][t.lower()] += 1
    seen = sorted(s for s in al if pairs[s])
    if n:
        ts = sorted(set(al.values()))
        for s in seen[:n]:
            al[s] = ts[(ts.index(al[s]) + 1) % len(ts)]
    bad = [(s, al[s], dict(pairs[s])) for s in seen if set(pairs[s]) != {al[s]}]
    print(f"aliases {len(al)}; in the census {len(seen)} with {sum(sum(pairs[s].values()) for s in seen)} row uses; only in code the census does not "
          f"read (tables, copies) {len(al) - len(seen)}; rows without a census entry {stale}; contradicted {len(bad)}")
    for x in bad[:20]:
        print("  ", *x)
    print("CHECK " + ("FAILED" if bad else "OK"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
