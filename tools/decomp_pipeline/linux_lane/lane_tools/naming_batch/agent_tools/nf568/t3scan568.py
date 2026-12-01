#!/usr/bin/env python3
"""t3scan568.py <batch>: every T3_PORT_QUEUE.tsv line (columns 2 / 3, 0x-addresses, as land_check reads them) naming a row of the batch or
a relocation target of a row (evidence/callee_abs.tsv targets + renames targets). Prints tag, address, line number, which address hit."""
import sys, re, os
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = W + '/batches/' + b
rows = set(open(B + '/rows.txt').read().split())
tg = set()
if os.path.exists(B + '/evidence/callee_abs.tsv'):
    tg |= {l.split('\t')[1] for l in open(B + '/evidence/callee_abs.tsv') if l.strip()}
if os.path.exists(B + '/rename_targets.tsv'):
    tg |= {l.split('\t')[1] for l in open(B + '/rename_targets.tsv') if l.strip()}
q = open('/home/user/FableDecomp/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().splitlines()
for i, l in enumerate(q[1:], 2):
    r = l.split('\t')
    if len(r) < 3: continue
    m = {r[1].lower().replace('0x', '')} | {x.lower() for x in re.findall(r'0x([0-9a-fA-F]{8})', r[1] + ' ' + r[2])}
    hit = sorted(m & (rows | tg))
    if hit: print('%s\t%s\t%d\t%s\t%s' % (r[0], r[1], i, ','.join(('row:' if h in rows else 'target:') + h for h in hit), r[2][:120]))
