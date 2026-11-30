#!/usr/bin/env python3
"""slot_attrib.py <SLOT_CANDIDATES.tsv> <trkdiff.tsv>: tracker moves by the candidate groups present at each target, and agree_pdb lost by group."""
import sys, collections
g = collections.defaultdict(set)
for l in open(sys.argv[1]).read().splitlines()[1:]:
    q = l.split('\t'); g[q[1]].add(q[8] + (':alias' if q[9] == 'dtor_alias' else ''))
c = collections.Counter(); ap = collections.Counter()
for l in open(sys.argv[2]).read().splitlines()[1:]:
    q = l.split('\t'); gs = '+'.join(sorted(g.get(q[1], {'none'}))); c[(q[0], gs)] += 1
    if q[2] == 'agree_pdb' and q[3] != 'agree_pdb': ap[gs] += 1
for k, v in sorted(c.items(), key=lambda x: -x[1]): print(v, *k)
print('# agree_pdb lost, by group:')
for k, v in sorted(ap.items(), key=lambda x: -x[1]): print(v, k)
