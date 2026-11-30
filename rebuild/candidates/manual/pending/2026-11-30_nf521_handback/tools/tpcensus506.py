#!/usr/bin/env python3
"""tpcensus506.py <class> <out.txt> [extra header basenames...] (NF506 item 2, R505-1 unscoped new-name census set): every landed row
whose source or test names <class> as a whole word, plus every landed row whose source or test includes (transitively, through
rebuild/include) a header that names <class>. Text only, no compile; the list feeds tcensus504.sh. Prints the counts per reason."""
import os, re, sys, collections
R = "/home/user/FableDecomp"; cls, out = sys.argv[1], sys.argv[2]
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
W = re.compile(r"\b" + re.escape(cls) + r"\b"); INC = re.compile(r'#\s*include\s*[<"]([^">]+)[">]')
hdr = {}
for root, _, fs in os.walk(f"{R}/rebuild/include"):
    for fn in fs:
        p = os.path.join(root, fn); hdr[os.path.relpath(p, f"{R}/rebuild/include")] = open(p, encoding="utf-8", errors="replace").read()
naming = {h for h, t in hdr.items() if W.search(t)} | set(sys.argv[3:])
# transitive closure: a header that includes a naming header names it too
changed = True
while changed:
    changed = False
    for h, t in hdr.items():
        if h in naming: continue
        for m in INC.finditer(t):
            i = m.group(1)
            if i in naming or os.path.normpath(os.path.join(os.path.dirname(h), i)) in naming:
                naming.add(h); changed = True; break
why = collections.defaultdict(set)
for a, kv in ent.items():
    for k, d in (("Source", "src/compiled"), ("TestSource", "tests")):
        if not kv.get(k): continue
        p = f"{R}/rebuild/{d}/{kv[k]}"
        if not os.path.exists(p): continue
        t = open(p, encoding="utf-8", errors="replace").read()
        if W.search(t): why[a].add("names:" + k)
        for m in INC.finditer(t):
            if m.group(1) in naming: why[a].add("includes:" + m.group(1))
open(out, "w").write("".join(a + "\n" for a in sorted(why)))
open(out + ".why.tsv", "w").write("".join(f"{a}\t{' '.join(sorted(w))}\n" for a, w in sorted(why.items())))
print("naming headers", sorted(naming)); print("rows", len(why), collections.Counter(w.split(':')[0] for v in why.values() for w in v))
