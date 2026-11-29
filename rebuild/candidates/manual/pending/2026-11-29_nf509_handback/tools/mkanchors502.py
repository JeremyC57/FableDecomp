#!/usr/bin/env python3
"""mkanchors502.py <ANCHORS.tsv> <pairs.tsv> <rec.json> <out einit_anchors.tsv> [--plant addr]: the proposed rebuild/oracles/einit_anchors.tsv
lines: every open `_$E` initializer row (kind I) whose final anchor is ANCHORED and whose compiled datums (reloc_identity pairs) are all
file-static C names `_X` with one of them = `_X` of the anchored proc. --plant <addr>: that line's egor_object is swapped for another
object holding no such proc (the control: it must stay open)."""
import sys, csv, json, hashlib, re
R = "/home/user/FableDecomp"
an = list(csv.DictReader(open(sys.argv[1]), delimiter="\t")); rec = json.load(open(sys.argv[3]))
PL = sys.argv[sys.argv.index("--plant") + 1] if "--plant" in sys.argv else ""
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
cat = {l.split("\t")[0].lower().zfill(8) for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8").read().splitlines()[1:] if l.strip()}
dat = {}
for r in csv.DictReader(open(sys.argv[2]), delimiter="\t"):
    if r["sym_kind"] in ("data", "c", "vftable") and r["target"] not in cat and not r["symbol"].startswith("_$E"): dat.setdefault(r["witness"], set()).add(r["symbol"])
objs = sorted({x["egor_object"] for x in an if x["egor_object"] != "-"})
out = []
for x in an:
    a = x["target"]
    if x["kind"] != "I" or x["final"] != "ANCHORED" or rec.get(a, {}).get("status") != "standin" or not (rec[a].get("self_leaf") or "").startswith("_$E"): continue
    ds = dat.get(a, set())
    if not ds or not all(re.match(r"^_[A-Za-z]\w*$", s) for s in ds) or "_" + x["X"] not in ds: continue
    h = hashlib.sha1(open(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", "rb").read()).hexdigest()
    o = x["egor_object"]; note = f"NF502 anchor502: {x['verdict']} {x['basis']}".strip()
    if a == PL: o = next(y for y in objs if y != o and not y.lower().endswith(x["fablewin_object"].replace("\\", "/").split("/")[-1].lower())); note = "PLANTED control: wrong object"
    out.append((a, "I", o, x["X"], x["fablewin_object"], "_" + x["X"], h, note))
open(sys.argv[4], "w").write("row\tkind\tegor_object\tX\tfablewin_object\tdatum_symbol\trow_sha1\tbasis\n" + "".join("\t".join(r) + "\n" for r in out))
print(len(out), "lines")
