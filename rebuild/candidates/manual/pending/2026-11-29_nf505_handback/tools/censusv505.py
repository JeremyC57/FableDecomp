#!/usr/bin/env python3
"""censusv505.py (NF505: censusv491 + derived TU-local static renames listed TU_LOCAL, not BAD). censusv491.py <batch...>: the post-census gate finalize491 does not read. For each finalized batch: every OLD self spelling (selfren column
2, plus every renames.tsv old symbol) must be NONE in work/rs_<b>/REFS.tsv (the census ran with the unit's rows left out), and no line of
that REFS file may be TOO_MANY / NOT_COMPILED or carry a locked candidate that was not compiled. Writes batches/<b>/evidence/census_verdict.txt."""
import sys, os, csv
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for b in sys.argv[1:]:
    B = W + '/batches/' + b; refs = {r['symbol']: r for r in csv.DictReader(open(W + '/work/rs_%s/REFS.tsv' % b), delimiter='\t')}
    old = {l.split('\t')[1] for l in open(B + '/renames.tsv') if l.strip()}
    # NF505 (R504-1): a derived rename (EMBED_RENAMES.tsv) of a function-local static or its guard is TU-local: its storage class is
    # static, so no other object can reference it (its only witness is the row itself, whose table line is respelled with it)
    emb = {l.split('\t')[1] for l in open(B + '/EMBED_RENAMES.tsv').read().splitlines()[1:] if l.strip() and l.rstrip('\n').split('\t')[-1] == '3'} if os.path.exists(B + '/EMBED_RENAMES.tsv') else set()
    tul = sorted(old & emb); old = old - emb
    out = []; bad = 0
    for s in sorted(old):
        r = refs.get(s)
        v = 'MISSING' if not r else r['status'] + ((' locked:' + r['locked_not_compiled']) if r.get('locked_not_compiled') else '')
        ok = v == 'NONE'; bad += not ok
        out.append('%s\t%s\t%s\t%s' % ('OK' if ok else 'BAD', s, v, r['addresses'] if r else ''))
    other = [r for s, r in refs.items() if s not in old and (r['status'] in ('TOO_MANY', 'NOT_COMPILED') or r.get('locked_not_compiled'))]
    for r in other: bad += 1; out.append('BAD\t%s\t%s (new spelling line)\t%s' % (r['symbol'], r['status'], r['addresses']))
    out += ['TU_LOCAL\t%s\tderived rename of a function-local static (storage class static): no other object can bind it' % x for x in tul]
    open(B + '/evidence/census_verdict.txt', 'w').write('%s: old spellings %d, BAD %d\n' % (b, len(old), bad) + '\n'.join(out) + '\n')
    print(b, 'old', len(old), 'BAD', bad)
