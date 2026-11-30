#!/usr/bin/env python3
"""cls521.py: classify T1 pool lines by mangled-name shape: name_only when target and binder differ only in the leading identifier."""
import sys, re
def split(m):
    # returns (name, rest) for ?Ident@rest ; None if operator/template/C name
    if not m.startswith('?') or m.startswith('??'): return None
    i = m.find('@', 1)
    if i < 0: return None
    return m[1:i], m[i:]
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
hdr = rows[0]; out = []
from collections import Counter
c = Counter()
for r in rows[1:]:
    t, b = r[2], r[4]
    st, sb = split(t), split(b)
    if st and sb and st[1] == sb[1]: k = 'name_only'
    elif st and sb: k = 'scope_or_sig'
    else: k = 'special'
    c[k] += 1
    out.append((r[0], k))
for o in out: print(*o, sep='\t')
print(c, file=sys.stderr)
