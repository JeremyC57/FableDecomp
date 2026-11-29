#!/usr/bin/env python3
"""post483.py <batch> [holds.tsv]: after finalize482. (1) every ACCEPT row's NEW object (work/wd_<b>n) must DEF the pool's pdb_virtual
exactly and no longer DEF the landed QAE self (advisor: a name-only header match is not proof) -> else HOLD; (2) extra holds (address<TAB>
reason, e.g. T3_PORT_QUEUE mentions); (3) RESULTS.tsv / CHECKS.tsv keep every row (HOLD with reason); SELF_SYMBOLS.tsv, UNITS.tsv and
rows.txt keep ACCEPT rows only; held rows' rows/<a>.cpp (+ tests/) move to held/; rows_held.txt lists them."""
import sys, os, glob, csv, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); b = sys.argv[1]; B = A + '/batches/' + b
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
# NF490: keyed on every batch's selfren.tsv (address old new), so non-pool rows (the R488-3 access rows) are covered, not skipped
import glob as _g
for _f in _g.glob(A + '/batches/*/selfren.tsv'):
    for _l in open(_f):
        _q = _l.rstrip('\n').split('\t')
        if len(_q) > 2: pool[_q[0]] = [_q[0], _q[1], _q[2]]
extra = dict(l.rstrip('\n').split('\t', 1) for l in open(sys.argv[2]) if l.strip()) if len(sys.argv) > 2 else {}
R = [l.rstrip('\n').split('\t') for l in open(B + '/RESULTS.tsv')]
hdr, rows = R[0], R[1:]
for r in rows:
    a = r[0]
    if r[1] == 'ACCEPT':
        o = glob.glob('%s/work/wd_%sn/*/*/%s/%s.obj' % (A, b, a, a))
        d = {s[4:] for s in nf.ext_syms(o[0]) if s.startswith('DEF ')} if o else set()
        if a in pool and (pool[a][2] not in d or pool[a][1] in d):
            r[1] = 'HOLD'; r[4] = 'new object does not DEF the pool pdb_virtual %s (or still DEFs %s); ' % (pool[a][2], pool[a][1]) + r[4]
        elif a in pool: r[4] += '; new object DEFs %s (== pool pdb_virtual)' % pool[a][2]
    if a in extra and r[1] == 'ACCEPT': r[1] = 'HOLD'; r[4] = extra[a] + '; ' + r[4]
open(B + '/RESULTS.tsv', 'w').write('\n'.join('\t'.join(x) for x in [hdr] + rows) + '\n')
acc = [r[0] for r in rows if r[1] == 'ACCEPT']; held = [r[0] for r in rows if r[1] != 'ACCEPT']
for f in ('SELF_SYMBOLS.tsv', 'UNITS.tsv'):
    p = B + '/' + f
    if os.path.exists(p):
        L = open(p).read().splitlines()
        open(p, 'w').write('\n'.join([L[0]] + [l for l in L[1:] if l.split('\t')[0] in acc]) + '\n' if L else '')
open(B + '/rows.txt', 'w').write('\n'.join(acc) + '\n'); open(B + '/rows_held.txt', 'w').write('\n'.join(held) + '\n')
os.makedirs(B + '/held', exist_ok=True)
for a in held:
    for p in (B + '/rows/%s.cpp' % a, B + '/tests/%s_test.cpp' % a):
        if os.path.exists(p): shutil.move(p, B + '/held/' + os.path.basename(p))
print(b, 'ACCEPT', len(acc), 'HOLD', len(held))
