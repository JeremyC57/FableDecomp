#!/usr/bin/env python3
"""rederive569.py <batch dir>: reloc_bindings.tsv lines witnessed by each batch row, REPRODUCES / GONE against the row's new object
(evidence/callee/<a>_new.tsv, nf.py xr), and every new pair not tabled under the row (tabled under another witness, or untabled)."""
import sys
B = sys.argv[1]; T = '/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv'
rows = [l.strip() for l in open(B + '/rows.txt') if l.strip()]
tab = [l.split('\t') for l in open(T).read().splitlines()[1:]]; allp = {(s, t) for s, t, w in tab}
for a in rows:
    new = {tuple(l.split('\t')[:2][::-1]) for l in open(f'{B}/evidence/callee/{a}_new.tsv') if len(l.split('\t')) > 1 and len(l.split('\t')[0]) == 8}
    for s, t, w in tab:
        if w == a: print(a, s, t, 'REPRODUCES' if (s, t) in new else 'GONE', sep='\t')
    for s, t in sorted(new):
        if not any(x[0] == s and x[1] == t and x[2] == a for x in tab):
            print(a, s, t, 'NEW (tabled under another witness)' if (s, t) in allp else 'NEW (untabled)', sep='\t')
