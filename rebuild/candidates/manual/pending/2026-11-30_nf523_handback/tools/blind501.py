#!/usr/bin/env python3
"""blind501.py <tag> <PAIRS.tsv> <out.md-fragment> [<rows list>]: BLINDSPOT counts for a compiled sample (witness501 derive output).
Per symbol kind (func / data / vftable / c): leaf relocations, missing pair (no table line), witness-level (pair there, this row not its
witness), table-witnessed; the R499-2 defect (symbol != target self) by table class and target status; per row: >= 1 missing pair, and
the zero-witness stratum (rows that witness no table line at all) apart."""
import sys, json, collections
sys.path.insert(0, __file__.rsplit("/", 1)[0])
import witness501 as W
tag, pairs, outp = sys.argv[1], sys.argv[2], sys.argv[3]
xr = W.load_xr(tag)
wit = collections.Counter()
for (s, t), ws in W.table().items():
    for w in ws: wit[w] += 1
P = [l.split("\t") for l in open(pairs).read().splitlines()[1:]]
grades = collections.Counter(j["status"].split("(")[0] for j in xr.values())
k = collections.Counter(); oth = collections.Counter(); rows_m = collections.Counter(); rows_o = collections.Counter(); rowsets = collections.defaultdict(set); hs = []
for f in P:
    a, s, t, where, sk, dk, ts = f[0], f[3], f[4], f[5], f[6], f[7], f[8]
    wh = "missing" if where.startswith("missing") else where
    k[(dk, wh)] += 1; k[(dk, "all")] += 1
    if sk == "other_spelling": oth[(wh, ts)] += 1; rowsets["other"].add(a)
    if wh == "missing": rowsets["missing"].add(a)
    if sk == "other_spelling" and ts == "agree_pdb": rowsets["hidden_split"].add(a); hs.append(f)
    if sk == "other_spelling" and wh == "other_witness": rowsets["hidden_binder"].add(a)
graded = [a for a, j in xr.items() if j["status"].startswith(("MATCH", "RELOCATION"))]
zero = [a for a in graded if wit[a] == 0]
with open(outp, "w") as o:
    o.write("Rows compiled: %d (grades %s); graded rows: %d, of which %d witness no table line (zero-witness stratum).\n\n" % (len(xr), dict(grades), len(graded), len(zero)))
    o.write("| Kind | Leaf relocations | Missing pair (no table line) | Witness-level (pair under another witness) | Witnessed by this row |\n|---|---:|---:|---:|---:|\n")
    for dk in ("func", "data", "vftable", "c"):
        o.write("| %s | %d | %d | %d | %d |\n" % (dk, k[(dk, "all")], k[(dk, "missing")], k[(dk, "other_witness")], k[(dk, "same_witness")]))
    o.write("| all | %d | %d | %d | %d |\n\n" % tuple(sum(k[(dk, x)] for dk in ("func", "data", "vftable", "c")) for x in ("all", "missing", "other_witness", "same_witness")))
    o.write("R499-2 (the symbol is not the target's self), pairs by table class x target status:\n\n| Table | Target status | Pairs |\n|---|---|---:|\n")
    for (wh, ts), v in sorted(oth.items(), key=lambda kv: -kv[1]): o.write("| %s | %s | %d |\n" % (wh, ts, v))
    o.write("\nRows with >= 1 missing pair: %d; rows with >= 1 other-spelling pair: %d; rows binding another spelling at an agree_pdb target "
            "(a split the table hides): %d.\n" % (len(rowsets["missing"]), len(rowsets["other"]), len(rowsets["hidden_split"])))
    zm = len(rowsets["missing"] & set(zero)); o.write("Of the zero-witness rows, %d have >= 1 missing pair; %d have no relocation the table could record at all.\n" % (
        zm, sum(1 for a in zero if not xr[a].get("pairs"))))
    o.write("Rows binding another spelling where the table records that spelling under ANOTHER witness (a binder no table line names; a T1 "
            "respell wave driven by the table misses it): %d.\n" % len(rowsets["hidden_binder"]))
with open(outp.rsplit(".", 1)[0] + "_hidden_splits.tsv", "w") as o:
    o.write("witness\toff\tkind\tsymbol\ttarget\ttable\tself_check\tsym_kind\ttarget_status\ttarget_self\n")
    for f in hs: o.write("\t".join(f) + "\n")
print(open(outp).read())
