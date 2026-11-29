#!/usr/bin/env python3
"""pending484.py <batch>: for a ruling-pending batch (r1), after finalize484 + post483: every ACCEPT row becomes HOLD with the reason
`pending R484-k (every gate passed; ACCEPT on a yes): <the ACCEPT reason>` (k from CATEGORY.tsv: EMPTY_MODEL R484-2, unused pad straddle
R484-3, placeholder virtuals R484-4), so land_scripted lands nothing from it; SELF_SYMBOLS_PENDING.tsv / UNITS_PENDING.tsv keep their
lines (SELF_SYMBOLS.tsv / UNITS.tsv keep only the header). rows.txt = the pending rows (gates clean); rows_held.txt = the failed ones."""
import sys, os, csv
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = A + '/batches/' + b
cat = {r['address']: r for r in csv.DictReader(open(B + '/CATEGORY.tsv'), delimiter='\t')}
def rk(a):
    c = cat[a]; k = []
    if c['verdict'] == 'EMPTY_MODEL_OK': k.append('R484-2 (empty HEAD model)')
    if 'unused-pad-straddle-split' in c['detail']: k.append('R484-3 (unused pad straddles the base end)')
    if 'placeholder-virtuals-dropped' in c['detail']: k.append('R484-4 (placeholder virtuals dropped)')
    return ' + '.join(k) or 'R484-?'
L = [l.rstrip('\n').split('\t') for l in open(B + '/RESULTS.tsv')]
pend = []
for r in L[1:]:
    if r[1] == 'ACCEPT':
        r[1] = 'HOLD'; r[4] = 'pending %s (every gate passed; ACCEPT on a yes): %s' % (rk(r[0]), r[4]); pend.append(r[0])
    else: r[4] = '%s; %s' % (rk(r[0]), r[4])
open(B + '/RESULTS.tsv', 'w').write('\n'.join('\t'.join(x) for x in L) + '\n')
for f in ('SELF_SYMBOLS', 'UNITS'):
    p = B + '/%s.tsv' % f
    if os.path.exists(p):
        X = open(p).read().splitlines()
        open(B + '/%s_PENDING.tsv' % f, 'w').write('\n'.join([X[0]] + [l for l in X[1:] if l.split('\t')[0] in pend]) + '\n')
        open(p, 'w').write(X[0] + '\n')
open(B + '/rows.txt', 'w').write('\n'.join(pend) + '\n')
print(b, 'pending', len(pend), 'held', len(L) - 1 - len(pend))
