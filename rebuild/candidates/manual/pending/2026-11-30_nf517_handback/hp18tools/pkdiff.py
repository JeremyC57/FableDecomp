#!/usr/bin/env python3
"""pkdiff.py <pkdir> <out.tsv> <addr...>: pk_all HEAD v new per row (<pkdir>/<a>_head.tsv, _new.tsv, pk_all --tsv output): the copies
whose verdict or reach differ, every NEQ copy on each side, and the counts. A copy that is NEQ in new and not in HEAD, or whose reach
flips n -> y while NEQ, is a regression (NF352). Prints one summary line per row."""
import sys, collections
d, out = sys.argv[1], sys.argv[2]; addrs = sys.argv[3:]
def rd(p):
    r = {}
    for l in open(p):
        if l.startswith('#') or not l.strip(): continue
        f = l.rstrip('\n').split('\t')
        if len(f) < 9: continue
        r[(f[-1], f[2])] = (f[0], f[-2])   # (symbol, address) -> (verdict, reach)
    return r
o = open(out, 'w'); o.write('address\tside\tsymbol\tcopy_addr\tverdict_head\treach_head\tverdict_new\treach_new\tnote\n'); tot = collections.Counter()
for a in addrs:
    h, n = rd(f'{d}/{a}_head.tsv'), rd(f'{d}/{a}_new.tsv'); reg = 0
    for k in sorted(set(h) | set(n)):
        vh, rh = h.get(k, ('-', '-')); vn, rn = n.get(k, ('-', '-'))
        neq = lambda v: v.startswith('NEQ')
        note = ''
        if neq(vn) and not neq(vh): note = 'NEW_NEQ'
        elif neq(vn) and rh == 'n' and rn == 'y': note = 'REACH_FLIP'
        elif neq(vh) and not neq(vn): note = 'fixed'
        elif neq(vh) and neq(vn): note = 'debt_at_head'
        if note or (vh, rh) != (vn, rn):
            o.write(f'{a}\t-\t{k[0]}\t{k[1]}\t{vh}\t{rh}\t{vn}\t{rn}\t{note}\n'); tot[note or 'changed'] += 1
            if note in ('NEW_NEQ', 'REACH_FLIP'): reg += 1
    print(a, 'regressions', reg)
print(dict(tot))
