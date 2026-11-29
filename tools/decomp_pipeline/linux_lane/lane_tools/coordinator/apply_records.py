#!/usr/bin/env python3
"""apply_records.py <agent dir> <batch> [--skip-descr ADDR,...]: apply an agent's catalog relabels, self symbols and descriptive-name
lines for one batch to the repo (run from the repo root). Edits in place, never re-sorts a table, prints every change."""
import sys, os
A, B = sys.argv[1], sys.argv[2]
skip = set(sys.argv[sys.argv.index("--skip-descr") + 1].split(",")) if "--skip-descr" in sys.argv else set()

def rd(p): return open(p, encoding="utf-8").read().split("\n")
def wr(p, L): open(p, "w", encoding="utf-8").write("\n".join(L))

# catalog relabels (auto-re-candidates name column; manifest name + module columns)
cat = [l.split("\t") for l in rd(A + "/CATALOG.tsv")[1:] if l.strip()]
cat = [c for c in cat if len(c) > 4 and c[4] == B]
for c in cat:
    if "auto-re-candidates" in c[3]:
        p = "rebuild/oracles/auto-re-candidates.tsv"; L = rd(p)
        for i, l in enumerate(L):
            f = l.split("\t")
            if f[0] == c[0]:
                assert f[1].endswith(c[1].split("::")[-1]) or f[1] == c[1], (c[0], f[1], c[1])
                f[1] = c[2]; L[i] = "\t".join(f); print("catalog", c[0], "->", c[2])
        wr(p, L)
    elif "manifest" in c[3]:
        p = "rebuild/manifest/functions.tsv"; L = rd(p)
        nn, nm = [x.strip() for x in c[2].split(" / ", 1)]
        for i, l in enumerate(L):
            f = l.split("\t")
            if f[0] == c[0]:
                f[1] = nn; f[2] = nm; L[i] = "\t".join(f); print("manifest", c[0], "->", nn, "/", nm)
        wr(p, L)
    else:
        print("NOT APPLIED (manual):", "\t".join(c)[:160])

# self symbols
ssp = A + "/batches/" + B + "/SELF_SYMBOLS.tsv"
if os.path.exists(ssp):
    new = {}
    for l in rd(ssp)[1:]:
        c = l.split("\t")
        if len(c) > 2 and c[1]: new[c[0]] = c
    p = "rebuild/oracles/self_symbols.tsv"; L = rd(p)
    for i, l in enumerate(L):
        f = l.split("\t")
        if f[0] in new:
            c = new.pop(f[0])
            if f[1] != c[1]: print("self", f[0], f[1][:60], "->", c[1][:60]); f[1] = c[1]; f[2] = c[2]; L[i] = "\t".join(f)
    for a, c in sorted(new.items()):
        lg = c[3] if len(c) > 3 and c[3] else c[1]
        for i, l in enumerate(L[1:], 1):
            if l and l.split("\t")[0] > a: L.insert(i, "\t".join([a, c[1], c[2], lg])); print("self insert", a, c[1][:60]); break
    wr(p, L)

# descriptive names: REMOVE / REPLACES / add, for this batch's rows
rows = set(x.strip() for x in rd(A + "/batches/" + B + "/rows.txt") if x.strip())
p = "rebuild/oracles/descriptive_names.tsv"; L = rd(p)
for l in rd(A + "/DESCRIPTIVE.tsv")[1:]:
    c = l.split("\t")
    if len(c) < 3 or c[0] not in rows or c[0] in skip: continue
    idx = [i for i, x in enumerate(L) if x.split("\t")[0] == c[0]]
    if c[2] in ("REMOVE", "DELETE"):
        for i in reversed(idx): print("descr remove", L[i][:90]); del L[i]
    elif idx:
        print("descr replace", c[0], L[idx[0]].split("\t")[1][:50], "->", c[1][:50]); L[idx[0]] = l
        for i in reversed(idx[1:]): del L[i]
    else:
        L.insert(len(L) - 1 if L and L[-1] == "" else len(L), l); print("descr add", c[0], c[1][:60])
wr(p, L)
