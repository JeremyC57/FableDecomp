#!/usr/bin/env python3
"""mkovl509.py <overlay dir> <catalog.tsv or -> <batch dir>...: mkovl504.py, then (NF509) the batches' DESCRIPTIVE.tsv lines applied to a
copy of rebuild/oracles/descriptive_names.tsv in the overlay (a line for an address already listed replaces it, else appends; a line
whose symbol is `-DROP-` removes the address's line), and the batches' CATALOG_FIELDS.tsv lines applied to an overlay copy of
build_candidates.ps1 (field = value inside the address's block). Prints what it applied."""
import os, sys, subprocess, shutil, re
R = "/home/user/FableDecomp"; O, catf, batches = sys.argv[1], sys.argv[2], sys.argv[3:]
subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "mkovl504.py"), O, catf] + batches, check=True)
p = f"{O}/rebuild/oracles/descriptive_names.tsv"; shutil.copy(f"{R}/rebuild/oracles/descriptive_names.tsv", p)
L = open(p, encoding="utf-8").read().splitlines(); hdr, body = L[0], L[1:]; n = 0
for b in batches:
    f = f"{b}/DESCRIPTIVE.tsv"
    if not os.path.exists(f): continue
    for l in open(f, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        if len(q) < 3: continue
        body = [x for x in body if x.split("\t")[0] != q[0]]
        if q[1] != "-DROP-": body.append(l)
        n += 1
open(p, "w", encoding="utf-8").write("\n".join([hdr] + body) + "\n"); print("descriptive lines applied", n)
cf = [l.split("\t") for b in batches if os.path.exists(f"{b}/CATALOG_FIELDS.tsv") for l in open(f"{b}/CATALOG_FIELDS.tsv").read().splitlines()[1:] if l.count("\t") >= 4]
if cf:
    q = f"{O}/rebuild/build_candidates.ps1"; os.makedirs(os.path.dirname(q), exist_ok=True)
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read()
    for _, a, fld, now, new, *_ in cf:
        i = ps.index(f"Address = '{a}'"); j = ps.index("\n    }", i); blk = ps[i:j]
        if re.search(rf"\n\s+{fld} = '[^']*'", blk): blk = re.sub(rf"(\n\s+{fld} = ')[^']*'", lambda m: m.group(1) + new + "'", blk)
        else: blk = blk + f"\n        {fld} = '{new}'"
        ps = ps[:i] + blk + ps[j:]
    open(q, "w", encoding="utf-8").write(ps); print("catalog fields applied", len(cf))
