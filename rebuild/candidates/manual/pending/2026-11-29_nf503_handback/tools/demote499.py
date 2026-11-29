#!/usr/bin/env python3
"""demote499.py <batch> <reason> <addr...>: turn ACCEPT rows of a finished run dir into HOLD (RESULTS verdict + reason; the address leaves
rows.txt, SELF_SYMBOLS.tsv, UNITS.tsv, head/payload.json and any TABLE_CHANGES line it witnesses), then remove every rows/ / tests/ file of
a row that is not ACCEPT (naming_batch/clean.py). Used for the flatten rows whose identity basis (flatten499 --id-basis pdb2) awaits R499-3a."""
import sys, os, json, glob, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = "/home/user/FableDecomp"
b, why, addrs = sys.argv[1], sys.argv[2], set(sys.argv[3:]); B = f"{W}/batches/{b}"
rl = open(f"{B}/RESULTS.tsv").read().splitlines(); out = [rl[0]]
for l in rl[1:]:
    f = l.split("\t")
    if f[0] in addrs and f[1] == "ACCEPT": f[1] = "HOLD"; f[4] = why + " (" + f[4][:60] + ")"
    out.append("\t".join(f))
open(f"{B}/RESULTS.tsv", "w").write("\n".join(out) + "\n")
acc = {l.split("\t")[0] for l in out[1:] if l.split("\t")[1] == "ACCEPT"}
_rows = open(f"{B}/rows.txt").read().split()
open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in _rows if a in acc))
for fn in ("SELF_SYMBOLS.tsv", "UNITS.tsv", "TABLE_CHANGES.tsv"):
    p = f"{B}/{fn}"
    if not os.path.exists(p): continue
    ls = open(p).read().splitlines()
    k = 3 if fn == "TABLE_CHANGES.tsv" else 0
    open(p, "w").write("\n".join([ls[0]] + [l for l in ls[1:] if l and l.split("\t")[k] not in addrs]) + "\n")
pj = json.load(open(f"{B}/head/payload.json")); pj["result"]["authored"] = [x for x in pj["result"]["authored"] if x["address"] in acc]
json.dump(pj, open(f"{B}/head/payload.json", "w"))
stale = [p for p in glob.glob(f"{B}/rows/*.cpp") + glob.glob(f"{B}/tests/*.cpp") if os.path.basename(p)[:8] not in acc]
if stale: subprocess.run(["python3", f"{R}/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py", W] + stale, capture_output=True)
print(b, "accept now", len(acc), "removed files", len(stale))
