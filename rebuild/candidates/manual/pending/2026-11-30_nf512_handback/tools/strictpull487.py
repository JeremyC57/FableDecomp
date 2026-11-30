#!/usr/bin/env python3
"""strictpull487.py <batch>: after strictpair485, list rows whose strict verdict goes RELOCATION_MATCH / MATCH (PASS) at HEAD -> HEADER_POLICY
in new (r449d: a header port), append them to batches/PULLED.tsv (finalize481 then forces HOLD), and write work/refscan_<b>_syms.txt from
renames.tsv without those rows (their old names are not renamed, so they need no census)."""
import sys, os, re, csv, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]
def verdicts(f):
    v = {}
    for l in open(f, errors='replace'):
        m = re.match(r'^([0-9a-f]{8}) +([A-Z_]+)', l)
        if m and m.group(2) != 'WARN': v[m.group(1)] = m.group(2)
    return v
h, n = verdicts(W + '/work/strict_%sh.log' % b), verdicts(W + '/work/strict_%sn.log' % b)
flip = sorted(a for a in n if h.get(a) in ('MATCH', 'RELOCATION_MATCH') and n[a] == 'HEADER_POLICY')
with open(W + '/batches/PULLED.tsv', 'a') as f:
    for a in flip: f.write('%s\t%s\tr449d strict check: %s PASS at HEAD -> HEADER_POLICY in new (a bodiless declaration of a class with a header): a header port, held\n' % (b, a, h[a]))
d = collections.defaultdict(set)
for r in csv.reader(open(W + '/batches/%s/renames.tsv' % b), delimiter='\t'):
    if r and r[0] not in flip: d[r[1]].add(r[0])
open(W + '/work/refscan_%s_syms.txt' % b, 'w').write(''.join('%s\t%s\n' % (s, ','.join(sorted(v))) for s, v in sorted(d.items())))
print(b, 'strict', dict(collections.Counter((h.get(a), n[a]) for a in n)), 'flips', flip)
