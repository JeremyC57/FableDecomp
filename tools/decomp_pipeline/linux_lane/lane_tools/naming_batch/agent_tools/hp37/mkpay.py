#!/usr/bin/env python3
"""mkpay.py <outdir> <rowsdir> <addr...>: <outdir>/head = recheck.py payload + oracle for the rows (HEAD), <outdir>/new = the same payload
with source_cpp replaced from <rowsdir>/<a>.cpp (and test_cpp from <rowsdir>/<a>_test.cpp when present); `leaf` from the new // Leaf: line.
Run from the repo root (lane env). The oracle stays in work/."""
import sys, os, json, subprocess, shutil, re
o, rd = sys.argv[1], sys.argv[2]; A = sys.argv[3:]
h = f"{o}/head"; n = f"{o}/new"; os.makedirs(h, exist_ok=True); os.makedirs(n, exist_ok=True)
r = subprocess.run(["python3", "-I", "-B", "tools/decomp_pipeline/linux_lane/lane_tools/recheck.py", h] + A, capture_output=True, text=True)
if r.returncode: print("RECHECK_FAIL", r.stderr[-800:]); sys.exit(1)
d = json.load(open(f"{h}/payload.json"))
for e in d["result"]["authored"]:
    a = e["address"]
    if not os.path.exists(f"{rd}/{a}.cpp"): print(a, "unchanged"); continue
    e["source_cpp"] = open(f"{rd}/{a}.cpp", encoding="utf-8").read()
    lf = re.search(r"^//\s*Leaf:\s*(\S+)", e["source_cpp"], re.M)
    if lf: e["leaf"] = lf.group(1)
    if os.path.exists(f"{rd}/{a}_test.cpp"): e["test_cpp"] = open(f"{rd}/{a}_test.cpp", encoding="utf-8").read()
    print(a, e.get("leaf"), e.get("flags"))
json.dump(d, open(f"{n}/payload.json", "w")); shutil.copy(f"{h}/oracle.tsv", f"{n}/oracle.tsv")
