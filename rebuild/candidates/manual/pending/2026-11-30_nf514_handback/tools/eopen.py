#!/usr/bin/env python3
"""eopen.py <rec.json> [out.tsv]: the open `_$E<n>` rows (R498-2) from a tracker dump: target, status, datum lines the table has for the
row as witness (data-symbol spellings), their statuses. Class: no_datum / datum_not_agree / done."""
import json, re, sys, collections
R = "/home/user/FableDecomp"
rec = json.load(open(sys.argv[1]))
E = re.compile(r"^_\$E\d+$"); D = re.compile(r"\?[^@]+@(?:[^@]+@)*@[0-4]")
datums = collections.defaultdict(set)
for l in open(R + "/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) >= 3 and D.match(f[0]): datums[f[2].lower()].add((f[0], f[1].lower()))
out = []
for t, r in sorted(rec.items()):
    names = r.get("names") or []
    if len(names) != 1 or not E.match(names[0]): continue
    ds = datums.get(t, set())
    if r["status"] == "agree_std": k = "done"
    elif not ds: k = "no_datum"
    else: k = "datum_not_agree"
    out.append((t, r["status"], k, names[0], r.get("landed", ""), r.get("source", ""), ";".join("%s=%s:%s" % (d[1], d[0][:60], rec.get(d[1], {}).get("status", "-")) for d in sorted(ds))))
c = collections.Counter((x[1], x[2]) for x in out); print(dict(c))
if len(sys.argv) > 2:
    with open(sys.argv[2], "w") as o:
        o.write("target\tstatus\tclass\tself\tlanded\tsource\tdatums\n"); [o.write("\t".join(x) + "\n") for x in out]
