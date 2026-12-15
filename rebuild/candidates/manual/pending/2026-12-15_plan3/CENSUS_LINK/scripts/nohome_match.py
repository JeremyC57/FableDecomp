#!/usr/bin/env python3
"""nohome_match.py FL : the 5,811 no-home pick-any symbols v landed leaves, on relocation TARGETS (scan2 h_target: names bound at exactly
one retail address are replaced by that address, the own name neutralised). Size >= 16, leaf hash shared by <= 3 landed rows. Then the
reloc_bindings join: does the no-home symbol (as a callee name) bind the candidate row's address? Writes NOHOME_LEAF_MATCH.tsv."""
import sys, collections
FL = sys.argv[1]
nohome = {l.split('\t')[0] for l in open(FL + '/PICKANY_DIFF_annot.tsv').read().splitlines()[1:] if l.split('\t')[6] == '-'}
tab = collections.defaultdict(set)
for l in open(FL + '/t69/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: tab[q[0]].add(q[1].lower())
per = collections.defaultdict(list); lh = collections.defaultdict(set)
for l in open(FL + '/scan2.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[0] == 'object': continue
    o, s, role, se, sz, hf, hs, ht = q
    if s in nohome: per[s].append((o, int(sz), ht))
    if role in ('leaf', 'both'): lh[ht].add((o, s))
rows = []; C = collections.Counter()
for s in sorted(nohome):
    cand = collections.defaultdict(set)
    for o, sz, ht in per[s]:
        L = lh.get(ht, set())
        if L and len(L) <= 3 and sz >= 16:
            for lo, ls in L:
                if ls != s: cand[(lo, ls)].add(o)
    if not cand: C['none'] += 1; continue
    n = len(cand); C['%d candidate(s)' % min(n, 3)] += 1
    for (lo, ls), os_ in sorted(cand.items()):
        b = 'binds the candidate address' if lo in tab.get(s, ()) else ('binds elsewhere: ' + ','.join(sorted(tab[s]))[:40]) if s in tab else 'unbound'
        if n == 1: C['single: ' + b.split(':')[0]] += 1
        rows.append((s, lo, ls, str(len(os_)), str(n), b, ' '.join(sorted(os_)[:6])))
open(FL + '/NOHOME_LEAF_MATCH.tsv', 'w').write('symbol\tlanded_row\tlanded_leaf\tn_copies_equal\tn_candidates\treloc_bindings\tcopy_objects\n' + ''.join('\t'.join(r) + '\n' for r in rows))
for k, v in sorted(C.items()): print(v, k)
