#!/usr/bin/env python3
"""index_includes.py: one pass over the landed row sources and rebuild/include. Writes idx/rows.tsv (addr, source, direct includes) and
idx/hdr_includers.tsv (header, direct row includers, transitive row includers). Read-only on the repo."""
import os, re, collections, sys
import nwlib
R = nwlib.ROOT
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)
ps = open(os.path.join(R, "rebuild/build_candidates.ps1"), encoding="utf-8-sig", errors="replace").read()
rows = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    a = kv.get("Address", "").lower().replace("0x", "")
    if a and kv.get("Source"): rows[a] = kv["Source"]
incroot = os.path.join(R, "rebuild/include")
hdr_inc = {}
for dp, dn, fn in os.walk(incroot):
    for f in fn:
        if not f.endswith((".h", ".hpp", ".inl")): continue
        p = os.path.join(dp, f); rel = os.path.relpath(p, incroot)
        try: t = open(p, encoding="utf-8", errors="replace").read()
        except OSError: continue
        hdr_inc[rel] = set()
        for i in INC.findall(t):
            c1 = os.path.normpath(os.path.join(os.path.dirname(rel), i)); c2 = os.path.normpath(i)
            hdr_inc[rel].add(c1 if os.path.exists(os.path.join(incroot, c1)) else c2)
def closure(h, memo={}):
    if h in memo: return memo[h]
    memo[h] = s = set(); st = [h]
    while st:
        x = st.pop()
        for y in hdr_inc.get(x, ()):
            if y not in s: s.add(y); st.append(y)
    return s
os.makedirs("idx", exist_ok=True)
direct = collections.Counter(); trans = collections.Counter()
with open("idx/rows.tsv", "w") as o:
    for a, src in sorted(rows.items()):
        try: t = open(os.path.join(R, "rebuild/src/compiled", src), encoding="utf-8", errors="replace").read()
        except OSError: t = ""
        incs = [os.path.normpath(i) for i in INC.findall(t)]
        hs = [i for i in incs if i in hdr_inc]
        thin = [i for i in incs if i.startswith("../src/compiled/")]
        allh = set(hs)
        for h in hs: allh |= closure(h)
        for h in set(hs): direct[h] += 1
        for h in allh: trans[h] += 1
        o.write("%s\t%s\t%s\t%s\n" % (a, src, ",".join(hs), ",".join(thin)))
with open("idx/hdr_includers.tsv", "w") as o:
    o.write("header\tdirect_rows\ttransitive_rows\n")
    for h in sorted(hdr_inc): o.write("%s\t%d\t%d\n" % (h, direct[h], trans[h]))
print(len(rows), "rows", len(hdr_inc), "headers")
