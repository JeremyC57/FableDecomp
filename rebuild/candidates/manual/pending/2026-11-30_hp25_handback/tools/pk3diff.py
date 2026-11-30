#!/usr/bin/env python3
"""pk3diff.py <out.tsv> <name>=<pk.tsv> ...: per copy symbol, the pk_all verdict / size / leafref / reach in each TSV (pk_all --tsv), every
copy whose verdict or size differs across them, and the EQ -> NEQ moves between consecutive columns (the first column is the base).
Prints the summary counts. No bytes."""
import sys
out = sys.argv[1]; cols = [a.split('=', 1) for a in sys.argv[2:]]
def rd(p):
    r = {}
    for l in open(p):
        if l.startswith('#') or not l.strip(): continue
        f = l.rstrip('\n').split('\t')
        if len(f) < 10: continue
        r.setdefault(f[9], []).append((f[0], f[2], f[5], f[6], f[7], f[8]))
    return {k: '|'.join(sorted(set(v[0] for v in vs))) + ':' + ','.join(sorted(set(v[2] for v in vs))) + ':' + ','.join(sorted(set(v[3] for v in vs))) + ':' + ''.join(sorted(set(v[4] for v in vs))) + ''.join(sorted(set(v[5] for v in vs))) for k, vs in r.items()}
ds = [(n, rd(p)) for n, p in cols]
syms = sorted(set().union(*[d.keys() for _, d in ds]))
o = open(out, 'w'); o.write('symbol\t' + '\t'.join(n for n, _ in ds) + '\tnote\n')
reg = 0; changed = 0
for s in syms:
    vals = [d.get(s, '-') for _, d in ds]
    if len(set(vals)) == 1: continue
    changed += 1; note = []
    for i in range(1, len(vals)):
        a, b = vals[i - 1].split(':')[0], vals[i].split(':')[0]
        if a == 'EQ' and b != 'EQ' and b != '-': note.append(f'EQ->{b} {ds[i-1][0]}->{ds[i][0]}'); reg += 1
    base, last = vals[0].split(':')[0], vals[-1].split(':')[0]
    if base == 'EQ' and last not in ('EQ', '-'): note.append(f'BASE_EQ_LAST_{last}')
    o.write(s + '\t' + '\t'.join(vals) + '\t' + (';'.join(note) or '-') + '\n')
for n, d in ds:
    c = {}
    for v in d.values(): k = v.split(':')[0]; c[k] = c.get(k, 0) + 1
    print(n, len(d), 'copies', ' '.join(f'{k}={c[k]}' for k in sorted(c)))
print('changed', changed, 'EQ_to_nonEQ', reg)
