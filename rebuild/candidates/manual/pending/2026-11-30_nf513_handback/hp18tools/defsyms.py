#!/usr/bin/env python3
"""defsyms.py <set.txt> <obj...>: definer census (the definers.py idea, from objects): every external code/data symbol the given
objects define (not `?A0x` TU-local) mapped to the landed rows whose self_symbols.tsv symbol it is, excluding addresses in <set.txt>.
Prints symbol, kind in the defining object, landed self addresses. Repo root, python3 -I -B, lane env sourced."""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
setA = set(open(sys.argv[1]).read().split())
selfmap = collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: selfmap[q[1]].add(q[0])
seen = {}
for p in sys.argv[2:]:
    syms, secs, raw, relocs = K.coff(p)
    for s in syms.values():
        if s['cls'] == 2 and s['sec'] > 0 and '?A0x' not in s['name']:
            seen.setdefault(s['name'], set()).add(K.kind_of(secs, s['sec'], 2))
for n, k in sorted(seen.items()):
    other = sorted(selfmap.get(n, set()) - setA)
    if other: print(n, ','.join(sorted(k)), ' '.join(other))
