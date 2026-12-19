#!/usr/bin/env python3
"""mk_coffonly.py: the link's unresolved set from coff.tsv (U symbols no object defines, minus in-object /alternatename hits),
written as $LP/coffonly/link.log in link.exe's LNK2001 format, so analyze.py can classify it without a link."""
import collections, os
LP = os.environ['LP']; os.makedirs(f'{LP}/coffonly', exist_ok=True)
D = set(); U = collections.defaultdict(set); A = {}; drop = set()
for l in open(f'{LP}/rows.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if q[1] == 'fat': drop.update(x for x in q[4].split(',') if x)
for l in open(f'{LP}/coff.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[0] in drop: continue
    if q[1] in 'DC': D.add(q[2])
    elif q[1] == 'U': U[q[2]].add(q[0])
    elif q[1] == 'A': A[q[2]] = q[3]
with open(f'{LP}/coffonly/link.log', 'w') as f:
    for s, os_ in U.items():
        if s in D or (s in A and A[s] in D): continue
        for o in sorted(os_): f.write(f'{o}.obj : error LNK2001: unresolved external symbol {s}\n')
