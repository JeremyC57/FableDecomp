#!/usr/bin/env python3
"""vt_summary.py <VT_CENSUS.tsv> <out_summary.tsv>: HP24 item 3 summary of the slot census: counts by table_status, by table_status x
self_match, the slot-0 deleting destructors apart (??_E / ??_G symbols, whose retail self is often the other spelling), and distinct
(symbol, retail address) pairs per status. Text only."""
import sys, collections
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]).read().splitlines()[1:] if l.strip()]
out = open(sys.argv[2], 'w'); w = lambda *c: out.write('\t'.join(str(x) for x in c) + '\n')
objs = {r[0] for r in rows}; vts = {(r[0], r[1]) for r in rows if r[1] != '-'}
w('measure', 'key', 'count')
w('rows', 'census rows (one line each at least)', len(objs)); w('rows', 'rows defining >= 1 ??_7', len({r[0] for r in rows if r[1] != '-'})); w('rows', 'rows defining none', len({r[0] for r in rows if r[5] == 'NONE_DEFINED'})); w('rows', 'rows without an object', len({r[0] for r in rows if r[5] == 'NO_OBJECT'}))
w('vftables', '(row, ??_7) definitions', len(vts)); w('vftables', 'distinct ??_7 symbols', len({r[1] for r in rows if r[1] != '-'}))
c = collections.Counter(r[5] for r in rows); [w('slots_by_status', k, v) for k, v in sorted(c.items())]
c2 = collections.Counter((r[5], r[8], 'dtor' if r[3][:4] in ('??_E', '??_G') else 'other') for r in rows if r[2] != '-')
[w('slots_by_status_self_kind', '/'.join(k), v) for k, v in sorted(c2.items())]
d = collections.defaultdict(set)
for r in rows:
    if r[2] != '-': d[r[5]].add((r[3], r[4]))
[w('distinct_pairs_by_status', k, len(v)) for k, v in sorted(d.items())]
dn = collections.defaultdict(set)
for r in rows:
    if r[2] != '-' and r[8] == 'n': dn[r[5]].add((r[3], r[4]))
[w('distinct_pairs_self_differs_by_status', k, len(v)) for k, v in sorted(dn.items())]
