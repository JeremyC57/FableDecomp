#!/usr/bin/env python3
"""drophold503.py <batch> <addr> <reason>: turn one ACCEPT row of a gen run dir into a HOLD (coordinator note 3 and similar post-finish
gates): RESULTS verdict HOLD + reason, LEDGER line HOLD, the address dropped from rows.txt / UNITS / SELF_SYMBOLS / renames / selfren /
head/payload.json; rows/<a>.cpp is kept as work/held_<b>/<a>.cpp (the clean.py removal is the caller's)."""
import sys, os, json, shutil
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b, a, why = sys.argv[1:4]; B = f"{W}/batches/{b}"
def rw(p, f):
    if not os.path.exists(p): return
    L = open(p).read().split("\n"); open(p, "w").write("\n".join(f(L)))
rw(f"{B}/RESULTS.tsv", lambda L: [("\t".join([x.split("\t")[0], "HOLD"] + x.split("\t")[2:4] + [why]) if x.split("\t")[0] == a else x) for x in L])
rw(f"{B}/evidence/LEDGER.tsv", lambda L: [("\t".join(x.split("\t")[:2] + ["post-finish", "HOLD", why] + x.split("\t")[5:]) if x.split("\t")[0] == a else x) for x in L])
for f in ("rows.txt", "UNITS.tsv", "SELF_SYMBOLS.tsv", "renames.tsv", "selfren.tsv"):
    rw(f"{B}/{f}", lambda L: [x for x in L if x.split("\t")[0].split()[0:1] != [a] and x.strip() != a])
p = f"{B}/head/payload.json"; j = json.load(open(p)); j["result"]["authored"] = [r for r in j["result"]["authored"] if r["address"] != a]; json.dump(j, open(p, "w"))
os.makedirs(f"{W}/work/held_{b}", exist_ok=True)
for d in ("rows", "tests"):
    s = f"{B}/{d}/{a}.cpp" if d == "rows" else f"{B}/{d}/{a}_test.cpp"
    if os.path.exists(s): shutil.copy(s, f"{W}/work/held_{b}/" + os.path.basename(s)); print("COPIED", s)
