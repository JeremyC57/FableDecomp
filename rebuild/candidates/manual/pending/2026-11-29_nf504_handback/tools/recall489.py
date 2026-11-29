#!/usr/bin/env python3
"""recall489.py <out dir>: recall control for ref_scan489's R487-2 candidate rule (run from work/rsroot, S set).
Every landed row whose current source still has an entry in the symbol cache (work/symcache, key = sha1(Source + flags + text), so the
cached object IS the HEAD object) gives its object's `?M@S...@@` member symbols (DEF and UND). Each (row, symbol) pair is a known
reference; the rule must make the row a candidate for that symbol. ref_scan489 --dumpcand writes every symbol's uncapped candidates;
a pair whose row is not among them is a recall MISS; the same pairs under the old (NF481 round 2) rule
(--oldrule) split it: LOST = the old rule had the row and the new rule drops it (the tightening's own recall cost), MISS_BOTH = neither
(references the row text never names, e.g. vftable slots a shared header emits: a limit of the identifier rule itself). Output <out>/recall.tsv (symbol, row, verdict) and a summary line."""
import os, sys, re, json, hashlib, subprocess
sys.path.insert(0, "tools/decomp_pipeline"); out = sys.argv[1]; sys.argv = ["x"]
import naming_status as ns
os.makedirs(out, exist_ok=True)
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); CACHE = W + "/work/symcache"
ent = ns.landed_rows(); pairs = []
for a, e in ent.items():
    try: t = open("rebuild/src/compiled/" + e["Source"], encoding="utf-8", errors="replace").read()
    except OSError: continue
    k = hashlib.sha1((e["Source"] + "\0" + (e.get("CompilerFlags") or "") + "\0" + t).encode("utf-8", "replace")).hexdigest()
    f = CACHE + "/" + k + ".syms"
    if not os.path.exists(f): continue
    for s in open(f, encoding="latin1").read().split("\n"):
        if re.match(r'^\?[A-Za-z_]\w*@[A-Za-z_]\w*@', s): pairs.append((s, a))
syms = sorted({s for s, a in pairs})
open(out + "/syms.txt", "w").write("".join(s + "\n" for s in syms))
r = subprocess.run(["python3", W + "/tools/ref_scan489.py", out + "/rs", out + "/syms.txt", "--dumpcand", out + "/cand.json"], capture_output=True, text=True)
if r.returncode: print(r.stdout[-2000:], r.stderr[-2000:]); sys.exit(1)
r = subprocess.run(["python3", W + "/tools/ref_scan489.py", out + "/rs", out + "/syms.txt", "--dumpcand", out + "/cand_old.json", "--oldrule"], capture_output=True, text=True)
if r.returncode: print(r.stdout[-2000:], r.stderr[-2000:]); sys.exit(1)
cand = json.load(open(out + "/cand.json")); old = json.load(open(out + "/cand_old.json")); miss = 0; lost = 0
with open(out + "/recall.tsv", "w") as o:
    o.write("symbol\trow\tverdict\n")
    for s, a in pairs:
        n_ = a in set(cand.get(s, ())); o_ = a in set(old.get(s, ()))
        v = "HIT" if n_ else ("LOST" if o_ else "MISS_BOTH"); miss += not n_; lost += v == "LOST"; o.write("%s\t%s\t%s\n" % (s, a, v))
print("rows", len({a for s, a in pairs}), "pairs", len(pairs), "symbols", len(syms), "MISS (new rule)", miss, "LOST (old rule hit, new rule miss)", lost)
