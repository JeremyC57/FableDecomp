#!/usr/bin/env python3
"""selfcensus486.py <batch> <census.tsv>: per batch row, every compiled HEAD census object (work/g/<c>_D/<c>.obj) of its candidates:
does it DEF / UND the old self (pool landed_self) or the new self (pool pdb_virtual)? Also reloc_bindings.tsv lines naming the old self.
-> batches/<b>/evidence/selfcensus.txt; verdict per row NONE (old self referenced nowhere) / REFS (list) / NO_OBJ (a candidate not compiled)."""
import sys, os, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); b = sys.argv[1]; B = A + '/batches/' + b; R = '/home/user/FableDecomp'
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
# NF490: keyed on every batch's selfren.tsv (address old new), so non-pool rows (the R488-3 access rows) are covered, not skipped
import glob as _g
for _f in _g.glob(A + '/batches/*/selfren.tsv'):
    for _l in open(_f):
        _q = _l.rstrip('\n').split('\t')
        if len(_q) > 2: pool[_q[0]] = [_q[0], _q[1], _q[2]]
cand = {l.split('\t')[0]: [x for x in l.rstrip('\n').split('\t')[2].split(',') if x] for l in open(sys.argv[2]) if not l.startswith('address')}
tab = open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8').read().splitlines()
out = []
for a in open(B + '/rows.txt').read().split():
    old, new = pool[a][1], pool[a][2]; refs = []; miss = []
    for c in cand.get(a, []):
        o = A + '/work/g/%s_D/%s.obj' % (c, c)
        if not os.path.exists(o): miss.append(c); continue
        ex = nf.ext_syms(o)
        for s in ex:
            k, nm = s[:3], s[4:]
            if nm == old: refs.append('%s:%s-old' % (c, k))
            if nm == new: refs.append('%s:%s-new' % (c, k))
    tl = [l.split('\t')[0] for l in tab if l.split('\t')[0] == old]
    oldrefs = [r for r in refs if r.endswith('-old') and not r.startswith(a + ':')]
    v = 'NO_OBJ' if miss else ('REFS' if oldrefs or tl else 'NONE')
    out.append('%s\t%s\tcandidates=%s\trefs=%s\ttable_old=%d\tmissing=%s' % (a, v, ','.join(cand.get(a, [])), ';'.join(refs), len(tl), ','.join(miss)))
open(B + '/evidence/selfcensus.txt', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
