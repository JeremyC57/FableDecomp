#!/usr/bin/env python3
import sys, re
from collections import Counter
def parse(m):
    if not m.startswith('?') or m.startswith('??$') : return None
    if m.startswith('??'):
        op = m[1:3]; rest = m[3:]
        j = rest.find('@@')
        if j < 0: return None
        return op, rest[:j], rest[j+2:]
    i = m.find('@', 1); j = m.find('@@', 1)
    if j < 0: return None
    if i == j: return m[1:i], '', m[j+2:]
    return m[1:i], m[i+1:j], m[j+2:]
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
c = Counter()
for r in rows[1:]:
    t, b = parse(r[2]), parse(r[4])
    if not t or not b: k = 'unparsed'
    elif '$' in t[1] or '$' in b[1]: k = 'template_scope'
    elif t[1] != b[1]: k = 'scope_diff'
    elif t[0] == b[0] and t[2] != b[2]:
        k = 'sig_only:' + ('quals' if t[2][3:] == b[2][3:] else 'types')
    elif t[2] == b[2]: k = 'name_only'
    else: k = 'name+sig:' + ('quals' if t[2][3:] == b[2][3:] else 'types')
    c[k] += 1
    print(r[0], k, sep='\t')
print(c, file=sys.stderr)
