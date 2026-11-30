"""purecheck.py <base> <slot>: RHP7-10 check for a pure slot: every descendant's primary-vftable entry at that index, its PDB-checked
name's method part, and whether every named one agrees. Repo root."""
import sys, os, re, collections; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vtlib as V
b, k = sys.argv[1], int(sys.argv[2]); c = collections.Counter(); n = 0
for cls, bl in V.ALLB.items():
    if b not in bl: continue
    va, sl = V.primary(cls); f = sl.get(k)
    if not f or f == '00bfea08': c['(pure)'] += 1; continue
    s = V.NAME.get(f)
    c[re.match(r'\?(\w+)@', s).group(1) if s and re.match(r'\?(\w+)@', s) else '(unnamed)'] += 1
print(b, k, dict(c))
