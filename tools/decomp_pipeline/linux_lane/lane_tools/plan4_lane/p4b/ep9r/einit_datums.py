#!/usr/bin/env python3
"""einit_datums.py REC_JSON ADDR_INVENTORY REPO OUT_DIR
Which open datums gate the open `_$E<n>` initializer / atexit rows (tracker rule R498-2: a `_$E` row closes when every datum it binds
is agree_pdb at the datum's own address). Reads reloc_bindings.tsv (one witness per (symbol, target), so the datum list per row is a
lower bound). Writes EINIT_SUMMARY.tsv and EINIT_DATUMS.tsv (one line per open datum that an open `_$E` row witnesses). Read-only."""
import collections, json, os, re, sys
REC, INV, REPO, OUT = sys.argv[1:5]
r = json.load(open(REC))
inv = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(INV).read().splitlines()[1:]}
DATA = re.compile(r"\?[^@]+@(?:[^@]+@)*@[0-4]"); E = re.compile(r"^_\$E\d+$")
datums = collections.defaultdict(set); wit = collections.defaultdict(list)
for l in open(os.path.join(REPO, "rebuild/oracles/reloc_bindings.tsv"), encoding="utf-8", errors="replace").read().splitlines()[1:]:
    x = l.split("\t")
    if len(x) >= 3 and DATA.match(x[0]): datums[x[2].lower()].add(x[1].lower()); wit[x[1].lower()].append((x[0], x[2].lower()))
erow = lambda a: a in r and any(E.match(s) for s in (r[a].get("names") or []))
DONE = ("agree_std", "agree_pdb")
summ = collections.Counter(); status = collections.Counter()
for a, x in r.items():
    if not erow(a): continue
    status[x["status"]] += 1
    if x["status"] in DONE: continue
    ds = datums.get(a, set())
    summ[(x["status"], "no datum in the table (file-static, or witnessed by another row)" if not ds else "datums: " + " ".join(sorted({r.get(d, {}).get("status", "?") for d in ds})))] += 1
with open(os.path.join(OUT, "EINIT_SUMMARY.tsv"), "w") as o:
    o.write("einit_row_status\tdatum_state\trows\n")
    for k, v in sorted(status.items()): o.write("%s\t(all rows with a _$E self)\t%d\n" % (k, v))
    for k, v in summ.most_common(): o.write("%s\t%s\t%d\n" % (k[0], k[1], v))
# binder counts per (address, spelling) from the census (object truth; the table keeps one witness only)
nb = {}
import csv; csv.field_size_limit(1 << 30)
with open(os.path.join(REPO, "rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv"), encoding="utf-8", errors="replace") as f:
    h = f.readline().rstrip("\n").split("\t")
    for l in f:
        x = l.rstrip("\n").split("\t")
        if len(x) > 8: nb[(x[0], x[3])] = set(b for b in x[8].split(",") if re.fullmatch(r"[0-9a-f]{8}", b))
def dtype(s):
    m = re.search(r"@@[0-4](.*)$", s); return m.group(1) if m else ""
n = 0
with open(os.path.join(OUT, "EINIT_DATUMS.tsv"), "w") as o:
    o.write("datum\tdatum_status\tfamily\tkind\tstandin_einit_rows (close with the datum)\tsplit_unknown_einit_rows (also need their own self fixed)\teinit_row_binds_pdb_spelling\tstandin_spellings\tbinder_rows_of_standin_spellings\ttype_of_standins_v_pdb\tpdb_spelling\tother_spellings (witness)\n")
    for d, ws in sorted(wit.items()):
        if d not in r or r[d]["status"] in DONE: continue
        ew = [w for w in ws if erow(w[1]) and r[w[1]]["status"] not in DONE]
        if not ew: continue
        pdb = r[d].get("pdb_spelling", ""); f = inv.get(d, ["", "", "?", "?"])
        oth = [w[0] for w in ws if w[0] != pdb]
        rows = set()
        for s in oth: rows |= nb.get((d, s), {w[1] for w in ws if w[0] == s})
        same = [dtype(s) == dtype(pdb) for s in oth] if pdb else []
        tm = "-" if not pdb else "same" if same and all(same) else "differs" if not any(same) else "mixed"
        es = sorted({w[1] for w in ew})
        o.write("\t".join([d, r[d]["status"], f[2], f[3], ",".join(a for a in es if r[a]["status"] == "standin"), ",".join(a for a in es if r[a]["status"] != "standin"),
                           "y" if any(w[0] == pdb for w in ew) else "n", str(len(oth)), str(len(rows)), tm, pdb,
                           " || ".join("%s (%s)" % w for w in ws if w[0] != pdb)]) + "\n"); n += 1
print("open datums behind open _$E rows:", n)
