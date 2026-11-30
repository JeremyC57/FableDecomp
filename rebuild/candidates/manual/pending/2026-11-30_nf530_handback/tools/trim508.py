#!/usr/bin/env python3
"""trim508.py <batch> <reason> <addr...>: move held rows out of batches/<b>/ into batches/<b>_hold/ (copies of their rows / orig / tests,
their lines of every per-row TSV; RESULTS verdict HOLD with <reason>); batches/<b>/ keeps the rest (head/payload.json filtered too).
Deletions go through naming_batch/clean.py (never rm)."""
import os, sys, json, shutil, glob, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b, why, hold = sys.argv[1], sys.argv[2], set(sys.argv[3:])
B = f"{W}/batches/{b}"; H = f"{B}_hold"; CLEAN = "/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py"
for d in ("rows", "orig/rows", "orig/tests", "tests", "head", "evidence"): os.makedirs(f"{H}/{d}", exist_ok=True)
gone = []
for a in hold:
    for p, q in ((f"rows/{a}.cpp",) * 2, (f"orig/rows/{a}.cpp",) * 2, (f"orig/tests/{a}_test.cpp",) * 2, (f"tests/{a}_test.cpp",) * 2):
        if os.path.exists(f"{B}/{p}"): shutil.copy(f"{B}/{p}", f"{H}/{q}"); gone.append(f"{B}/{p}")
for f in ("rows.txt",):
    L = open(f"{B}/{f}").read().split(); open(f"{H}/{f}", "w").write("".join(a + "\n" for a in L if a in hold)); open(f"{B}/{f}", "w").write("".join(a + "\n" for a in L if a not in hold))
for f in ("RESULTS.tsv", "SELF_SYMBOLS.tsv", "UNITS.tsv", "UNITS.tsv_in", "renames.tsv", "selfren.tsv", "TABLE_CHANGES.tsv", "HIDDEN_ADDS.tsv",
          "HAND_TABLE_CHANGES.tsv", "EMBED_RENAMES.tsv", "EMBED_TABLE.tsv", "DATUM_WITNESSES.tsv"):
    p = f"{B}/{f}"
    if not os.path.exists(p): continue
    L = open(p).read().splitlines(); hdr = L[0] if L and L[0].split("\t")[0] in ("address", "action", "row", "target") else None
    body = L[1:] if hdr else L
    def mine(l): return any(x in hold for x in l.split("\t")[:4] if len(x) == 8) or any(x in hold for x in l.split("\t")[0:1])
    keep = [l for l in body if l.strip() and not mine(l)]; held = [l for l in body if l.strip() and mine(l)]
    if f == "RESULTS.tsv": held = ["\t".join(l.split("\t")[:1] + ["HOLD"] + l.split("\t")[2:4] + [why]) for l in held]
    if f == "SELF_SYMBOLS.tsv": held = []
    open(p, "w").write("".join(x + "\n" for x in ([hdr] if hdr else []) + keep))
    open(f"{H}/{f}", "w").write("".join(x + "\n" for x in ([hdr] if hdr else []) + held))
pj = f"{B}/head/payload.json"
if os.path.exists(pj):
    d = json.load(open(pj)); au = d["result"]["authored"]
    json.dump({"result": {"authored": [x for x in au if x["address"] in hold]}}, open(f"{H}/head/payload.json", "w"))
    d["result"]["authored"] = [x for x in au if x["address"] not in hold]; json.dump(d, open(pj, "w"))
for g in glob.glob(f"{B}/evidence/*"):
    t = f"{H}/evidence/{os.path.basename(g)}"
    (shutil.copytree if os.path.isdir(g) else shutil.copy)(g, t) if not os.path.exists(t) else None
if gone: subprocess.run(["python3", CLEAN, W] + gone, check=True)
print("moved", sorted(hold), "files removed from", b, len(gone))
