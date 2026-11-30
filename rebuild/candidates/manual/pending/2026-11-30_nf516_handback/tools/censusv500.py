#!/usr/bin/env python3
"""censusv500.py (NF500): censusv491, but a CALLEE respell line of renames.tsv (an old symbol that is not a self spelling: the alloc rows'
constructor, NF500 a1) is read from its own census work/rs_<b>ctor/REFS.tsv and reported as INFO: other landed rows that still bind the
stand-in constructor spelling keep their own binding (R481-13a); the gate is the self spellings only.
censusv491.py <batch...>: the post-census gate finalize491 does not read. For each finalized batch: every OLD self spelling (selfren column
2, plus every renames.tsv old symbol) must be NONE in work/rs_<b>/REFS.tsv (the census ran with the unit's rows left out), and no line of
that REFS file may be TOO_MANY / NOT_COMPILED or carry a locked candidate that was not compiled. Writes batches/<b>/evidence/census_verdict.txt."""
import sys, os, csv
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for b in sys.argv[1:]:
    B = W + '/batches/' + b; refs = {r['symbol']: r for r in csv.DictReader(open(W + '/work/rs_%s/REFS.tsv' % b), delimiter='\t')}
    old = {l.split('\t')[1] for l in open(B + '/selfren.tsv') if l.strip()}
    callee = {l.split('\t')[1] for l in open(B + '/renames.tsv') if l.strip()} - old
    cref = {r['symbol']: r for r in csv.DictReader(open(W + '/work/rs_%sctor/REFS.tsv' % b), delimiter='\t')} if os.path.exists(W + '/work/rs_%sctor/REFS.tsv' % b) else {}
    out = []; bad = 0
    for s in sorted(old):
        r = refs.get(s)
        v = 'MISSING' if not r else r['status'] + ((' locked:' + r['locked_not_compiled']) if r.get('locked_not_compiled') else '')
        ok = v == 'NONE'; bad += not ok
        out.append('%s\t%s\t%s\t%s' % ('OK' if ok else 'BAD', s, v, r['addresses'] if r else ''))
    for s in sorted(callee):
        r = cref.get(s); out.append('INFO\t%s\t%s\t%s' % (s, r['status'] if r else 'NOT_CENSUSED', r['addresses'] if r else ''))
    other = [r for s, r in refs.items() if s not in old and (r['status'] in ('TOO_MANY', 'NOT_COMPILED') or r.get('locked_not_compiled'))]
    for r in other: bad += 1; out.append('BAD\t%s\t%s (new spelling line)\t%s' % (r['symbol'], r['status'], r['addresses']))
    open(B + '/evidence/census_verdict.txt', 'w').write('%s: old spellings %d, BAD %d\n' % (b, len(old), bad) + '\n'.join(out) + '\n')
    print(b, 'old', len(old), 'BAD', bad)
