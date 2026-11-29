#!/usr/bin/env python3
"""screen503.py <addrs...>: per address: T3_PORT_QUEUE hits (column 2 / unit column), Codex reserved, open COORDINATION_CLAIMS, lock owner."""
import sys, os, re
R = "/home/user/FableDecomp"; S = os.environ["S"]
t3 = [l.rstrip("\n").split("\t") for l in open(f"{R}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv", encoding="utf-8", errors="replace")]
hdr = t3[0]
res = open(f"{R}/rebuild/candidates/manual/pending/2026-11-22_codex_pass28/RESERVED.tsv", encoding="utf-8", errors="replace").read().lower() if os.path.exists(f"{R}/rebuild/candidates/manual/pending/2026-11-22_codex_pass28/RESERVED.tsv") else ""
cl = [l for l in open(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv", encoding="utf-8", errors="replace")] if os.path.exists(f"{R}/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv") else []
for a in sys.argv[1:]:
    a = a.lower(); why = []
    for f in t3[1:]:
        cols = " ".join(f[1:2] + [x for i, x in enumerate(f) if i < len(hdr) and hdr[i] in ("unit", "addresses")]).lower()
        if re.search(r"(0x)?" + a + r"\b", cols): why.append("T3:" + f[0])
    if a in res: why.append("RESERVED")
    for l in cl:
        if re.search(a, l.lower()) and "\tdone" not in l.lower(): why.append("CLAIM:" + l.split("\t")[0][:30])
    p = f"{S}/w22/nflocks/{a}/owner"; o = open(p).read().strip() if os.path.exists(p) else "released"
    if o not in ("released", "NF510"): why.append("LOCK:" + o)
    print(a, "OK" if not why else " ".join(why))
