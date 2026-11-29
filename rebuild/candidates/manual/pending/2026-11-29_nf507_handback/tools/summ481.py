#!/usr/bin/env python3
"""summ481.py <batch...>: one markdown table line per finalized batch (rows gated, ACCEPT, HOLD, TABLE_CHANGES / HAND_TABLE_CHANGES
actions, objgate / name_gate / pk / xrcheck counts over the ACCEPT rows, link verdict) and the HOLD reasons. Read-only."""
import sys, os, csv, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
print('| batch | rows gated | ACCEPT | HOLD | TABLE_CHANGES | HAND | ACCEPT gates | link |\n|---|---:|---:|---:|---|---|---|---|')
holds = []
for b in sys.argv[1:]:
    B = A + '/batches/' + b; E = B + '/evidence'
    acc = open(B + '/rows.txt').read().split()
    hr = [r for r in list(csv.reader(open(B + '_hold/RESULTS.tsv'), delimiter='\t'))[1:]] if os.path.exists(B + '_hold/RESULTS.tsv') else []
    def acts(f):
        if not os.path.exists(f): return 'none'
        c = collections.Counter(r[0] for r in list(csv.reader(open(f), delimiter='\t'))[1:] if r)
        return ', '.join('%d %s' % (n, k) for k, n in sorted(c.items())) or 'none'
    og = collections.Counter(l.split('\t')[1] for l in open(E + '/objgate_summary.tsv').read().splitlines() if l.split('\t')[0] in acc)
    ng = collections.Counter(l.split('\t')[-1] for l in open(E + '/namegate_summary.tsv').read().splitlines()[1:] if l.split('\t')[0] in acc)
    pk = collections.Counter(l.split('\t')[2] for l in open(E + '/pk_summary.txt').read().splitlines() if l.count('\t') >= 2 and l.split('\t')[0] in acc)
    xr = collections.Counter(l.split('\t')[1] for l in open(E + '/xrcheck.txt').read().splitlines() if '\t' in l and l.split('\t')[0] in acc)
    lv = open(E + '/linkverdict.txt').read().split('\n')[0].rsplit(' ', 1)[-1]
    g = 'objgate %s; name_gate %s; pk %s; xrcheck %s' % tuple(', '.join('%s %d' % kv for kv in sorted(x.items())) for x in (og, ng, pk, xr))
    print('| %s | %d | %d | %d | %s | %s | %s | %s |' % (b, len(acc) + len(hr), len(acc), len(hr), acts(B + '/TABLE_CHANGES.tsv'), acts(B + '/HAND_TABLE_CHANGES.tsv'), g, lv))
    holds += [(b, r[0], r[4]) for r in hr]
print()
for b, a, w in holds: print('- %s %s: %s' % (b, a, w[:220]))
