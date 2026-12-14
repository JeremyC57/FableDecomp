#!/usr/bin/env python3
# replace_self.py SELF_SYMBOLS.tsv : for an in-place kit, set the self_symbols.tsv line of each listed landed row (address symbol status
# leaf_given) to the given line (run from the repo root). The symbol must be the one the tree already has (an in-place regrade keeps the
# row's self; only its grade status changes); an address without a line is added. Idempotent.
import sys, csv
p = 'rebuild/oracles/self_symbols.tsv'; L = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
idx = {l.split('\t')[0]: i for i, l in enumerate(L)}; rep = add = same = 0
for r in csv.DictReader(open(sys.argv[1], encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE):
    line = '\t'.join([r['address'], r['symbol'], r['status'], r['leaf_given']])
    if r['address'] in idx:
        old = L[idx[r['address']]].split('\t')
        assert old[1] == r['symbol'], ('in-place row changes its self symbol', r['address'], old[1], r['symbol'])
        if L[idx[r['address']]] == line: same += 1; continue
        L[idx[r['address']]] = line; rep += 1
    else: L.append(line); idx[r['address']] = len(L) - 1; add += 1
open(p, 'w', encoding='utf-8').write('\n'.join(L) + '\n'); print('self_symbols lines replaced', rep, 'added', add, 'already so', same)
