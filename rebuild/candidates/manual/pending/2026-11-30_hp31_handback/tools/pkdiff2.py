#!/usr/bin/env python3
"""pkdiff2.py <head.tsv> <new.tsv>: pk_all --tsv HEAD v new, keyed on (symbol, address): verdict changes, reach / leafref flips, copies only
one side has. Prints counts and every changed line (symbol, address, head verdict/size/reach, new verdict/size/reach)."""
import sys, collections
def rd(p):
    d = {}
    for l in open(p):
        if l.startswith('#') or not l.strip(): continue
        f = l.rstrip('\n').split('\t')
        if len(f) < 10: continue
        d[(f[9], f[2])] = (f[0], f[5], f[7], f[8])
    return d
h, n = rd(sys.argv[1]), rd(sys.argv[2]); c = collections.Counter()
for k in sorted(set(h) | set(n)):
    a, b = h.get(k), n.get(k)
    if a == b: c['same'] += 1; continue
    if a and b and a[0] == 'EQ' and b[0] != 'EQ': t = 'EQ_TO_' + b[0]
    elif a and b and a[0] != 'EQ' and b[0] == 'EQ': t = a[0] + '_TO_EQ'
    elif not a: t = 'NEW_ONLY'
    elif not b: t = 'HEAD_ONLY'
    elif a[0] != b[0]: t = a[0] + '_TO_' + b[0]
    elif a[3] != b[3]: t = 'REACH_' + a[3] + b[3]
    else: t = 'SIZE_OR_LEAFREF'
    c[t] += 1; print(t, k[0][:110], k[1], '/'.join(a) if a else '-', '/'.join(b) if b else '-', sep='\t')
print('#', dict(c))
