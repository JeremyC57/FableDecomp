#!/usr/bin/env python3
"""incwalk.py <root> <header rel to rebuild/include> [<extra header>...]: every file under rebuild/src, rebuild/tests and rebuild/include
that reaches one of the headers through a transitive `#include "..."` chain (macros ignored: a superset). Resolves each include against
the file's own directory, rebuild/include and rebuild/. Prints `kind<TAB>path<TAB>chain` (kind src / test / include)."""
import sys; sys.dont_write_bytecode = True
import os, re, collections
root = sys.argv[1]; RB = os.path.join(root, "rebuild"); INC = os.path.join(RB, "include")
targets = {os.path.realpath(os.path.join(INC, h)) for h in sys.argv[2:]}
files = []
for d in ("src", "tests", "include"):
    for dp, dn, fn in os.walk(os.path.join(RB, d)):
        for f in fn:
            if f.endswith((".cpp", ".h", ".hpp", ".inl", ".c")): files.append(os.path.realpath(os.path.join(dp, f)))
rx = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
edges = collections.defaultdict(set)   # includee -> includers
for f in files:
    try: t = open(f, errors="replace").read()
    except OSError: continue
    for inc in rx.findall(t):
        for base in (os.path.dirname(f), INC, RB):
            p = os.path.realpath(os.path.join(base, inc))
            if os.path.exists(p): edges[p].add(f); break
reach = {t: os.path.basename(t) for t in targets}; q = list(targets)
while q:
    x = q.pop()
    for y in edges.get(x, ()):
        if y not in reach: reach[y] = reach[x] + " <- " + os.path.relpath(y, RB); q.append(y)
for p, ch in sorted(reach.items()):
    rel = os.path.relpath(p, RB)
    if p in targets: continue
    k = "src" if rel.startswith("src/") else "test" if rel.startswith("tests/") else "include"
    print(f"{k}\t{rel}\t{ch}")
