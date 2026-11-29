#!/usr/bin/env python3
"""censuscand483.py <out> <addr...>: self-census candidates per row (advisor prefilter): landed row sources (catalog Source) naming BOTH
the class leaf and the method of the row's old self (word match), minus the row itself; plus reloc_bindings.tsv lines naming the old self
(symbol column). Prints per row: n candidates, table lines; writes <out> (address, old_self, candidates comma-list, table_lines)."""
import sys, os, re, glob, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
# NF490: keyed on every batch's selfren.tsv (address old new), so non-pool rows (the R488-3 access rows) are covered, not skipped
import glob as _g
for _f in _g.glob(A + '/batches/*/selfren.tsv'):
    for _l in open(_f):
        _q = _l.rstrip('\n').split('\t')
        if len(_q) > 2: pool[_q[0]] = [_q[0], _q[1], _q[2]]
src2a = {}
for m in re.finditer(r"\bAddress = '([0-9A-Fa-f]{8})'.*?\bSource = '([^']*)'", nf.PS, re.S):
    src2a.setdefault(m.group(2), m.group(1).lower())
texts = {}
for s, a in src2a.items():
    p = R + '/rebuild/src/compiled/' + s
    try: texts[a] = open(p, encoding='utf-8', errors='replace').read()
    except Exception: pass
tab = [l.split('\t') for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace')]
out = open(sys.argv[1], 'w')
for a in sys.argv[2:]:
    old = pool[a][1]; meth = re.match(r'\?(\w+)@', old).group(1); leaf = old.split('@')[1]
    rc, rm = re.compile(r'\b%s\b' % re.escape(leaf)), re.compile(r'\b%s\b' % re.escape(meth))
    c = sorted(x for x, t in texts.items() if x != a and rc.search(t) and rm.search(t))
    tl = [l[0] + '>' + l[1] for l in tab if len(l) > 1 and l[0] == old]
    out.write('%s\t%s\t%s\t%s\n' % (a, old, ','.join(c), ';'.join(tl))); print(a, len(c), len(tl))
