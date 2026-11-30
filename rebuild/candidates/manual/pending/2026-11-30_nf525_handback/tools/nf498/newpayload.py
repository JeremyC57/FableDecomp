#!/usr/bin/env python3
"""newpayload.py <head payload dir> <rows dir> <out dir> [addr...]: the recheck payload of the new rows, built exactly as recheck.py
would build it from a tree holding them: source_cpp = the new text, leaf = its `// Leaf:` symbol (recheck.py's own regex). Oracle copied."""
import sys, json, re, os, shutil
hd, rows, out = sys.argv[1:4]; want = set(sys.argv[4:])
p = json.load(open(hd + "/payload.json")); os.makedirs(out, exist_ok=True); keep = []
for e in p["result"]["authored"]:
    a = e["address"]
    if want and a not in want: continue
    f = os.path.join(rows, a + ".cpp")
    if os.path.exists(f):
        src = open(f, encoding="utf-8").read(); e["source_cpp"] = src
        m = re.search(r"^//\s*Leaf:\s*(\S+)", src, re.M)
        if m: e["leaf"] = m.group(1)
    keep.append(e)
json.dump({"result": {"authored": keep}}, open(out + "/payload.json", "w"))
want_a = {e["address"] for e in keep}
with open(hd + "/oracle.tsv") as i, open(out + "/oracle.tsv", "w") as o:
    for k, l in enumerate(i):
        if k == 0 or l.split("\t")[0].lower() in want_a: o.write(l)
print(len(keep), "rows")
