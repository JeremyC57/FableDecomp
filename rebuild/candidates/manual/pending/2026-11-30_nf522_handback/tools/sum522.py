#!/usr/bin/env python3
"""sum522.py <T1_full.tsv> <cen_a.tsv> <scr.tsv>: census counts for items 1(b)-(d) and a merged per-line table on stdout (-m)."""
import sys
from collections import Counter, defaultdict
st, cen, scr = sys.argv[1:4]
P = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in list(open(st))[1:]}
C = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in list(open(cen))[1:]}
hdr = open(scr).readline().rstrip('\n').split('\t')
R = {}
for l in list(open(scr))[1:]:
    q = l.rstrip('\n').split('\t'); R[q[0]] = dict(zip(hdr, q))
sa = [o for o in P if P[o][5] == 'standin_alias']
print('(b) standin_alias lines', len(sa))
c = Counter((R[o]['thdr'] != '-', R[o]['inc']) for o in sa); print('  header exists / include:', dict(c))
inc = [o for o in sa if R[o]['inc'] in ('direct', 'trans')]
print('  rows including the real header: lines %d (direct %d, trans %d), binders %d' % (len(inc), sum(R[o]['inc'] == 'direct' for o in inc),
      sum(R[o]['inc'] == 'trans' for o in inc), len({R[o]['binder'] for o in inc})))
mc = Counter(R[o]['member'].split(':')[0] for o in inc); print('  member state:', dict(mc))
for o in inc: print('   ', o, R[o]['binder'], R[o]['thdr'], R[o]['inc'], R[o]['member'][:90], R[o]['t3b'], R[o]['stale'], C[o][2], sep='\t')
print('(c) needs_port (engine header exists, row lacks it directly and transitively, local class model in the row)')
g = defaultdict(lambda: [0, set(), set()])
for o, r in R.items():
    if r['thdr'] != '-' and r['inc'] == 'no' and r['local'] != '-':
        x = g[r['thdr']]; x[0] += 1; x[1].add(r['binder']); x[2].add(r['target'])
print('  lines %d, headers %d' % (sum(v[0] for v in g.values()), len(g)))
for h, v in sorted(g.items(), key=lambda kv: (-len(kv[1][1]), -kv[1][0], kv[0])): print('  ', h, v[0], len(v[1]), len(v[2]), sep='\t')
print('(d) screens')
print('  t3 binder held lines', sum(r['t3b'] != '-' for r in R.values()), 'binders', len({r['binder'] for r in R.values() if r['t3b'] != '-'}))
print('  t3 target-only hits', sum(r['t3b'] == '-' and r['t3t'] != '-' for r in R.values()))
print('  stale (identifier gone)', sum(r['stale'].startswith('stale') for r in R.values()), 'nosrc', sum(r['stale'] == 'nosrc' for r in R.values()))
print('  no table line for (binder spelling, target, binder)', sum(r['table'] == '-' for r in R.values()))
print('  already PDB (pool line from the 160-char cut: full binder spelling = target)', sum(C[o][2] == 'identical' for o in R))
print('  locks held by others', Counter(r['lock'] for r in R.values() if r['lock'] not in ('-', 'released', 'NF522')))
print('  open claims', sum(r['claim'] != '-' for r in R.values()), ' hp27', sum(r['hp27'] != '-' for r in R.values()))
