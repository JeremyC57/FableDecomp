#!/usr/bin/env python3
"""src508.py <addr>...: print each address's catalog Source / TestSource / flags and its `// Leaf:` lines (read only)."""
import re, sys
R = "/home/user/FableDecomp"
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a: ent[a] = kv
for a in sys.argv[1:]:
    a = a.lower().replace("0x", ""); kv = ent.get(a)
    if not kv: print(a, "NOT_IN_CATALOG"); continue
    p = f"{R}/rebuild/src/compiled/{kv.get('Source','')}"
    try: leaves = [l.strip() for l in open(p, encoding="utf-8", errors="replace") if "// Leaf:" in l]
    except OSError: leaves = ["NO_SOURCE"]
    print(a, kv.get("Source"), kv.get("TestSource"), kv.get("CompilerFlags", ""), "|", " ; ".join(leaves))
