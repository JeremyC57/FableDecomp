#!/usr/bin/env python3
"""tabsim.py <reloc_bindings.tsv> <TABLE_CHANGES.tsv>...: apply the files in order exactly as naming_batch/apply_table.py would (an add of
an existing (symbol, target) pair is a miss, a delete / replace of a missing pair is a miss, and a file with any miss writes nothing),
in memory only. Prints each file's counts and misses."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import re
from collections import defaultdict
L = open(sys.argv[1]).read().split('\n')[:-1]; rows = [l.split('\t') for l in L[1:]]
for fn in sys.argv[2:]:
    rs = [list(r) for r in rows]; idx = defaultdict(list)
    for i, r in enumerate(rs): idx[(r[0], r[1])].append(i)
    c = defaultdict(int); miss = []; dele = set()
    for l in open(fn).read().splitlines()[1:]:
        if not l.strip(): continue
        f = l.split('\t'); act, sym, tg = f[0], f[1], f[2].lower().replace('0x', ''); wit = f[3].lower().replace('0x', '') if len(f) > 3 else ''
        if '->' in wit: wit = wit.split('->')[-1].strip()
        if wit and not re.fullmatch(r'[0-9a-f]{8}', wit): miss.append('bad witness ' + l); continue
        if act == 'delete':
            if (sym, tg) in idx: dele.update(idx[(sym, tg)]); c['delete'] += 1
            else: miss.append(l)
        elif act == 'add':
            if (sym, tg) in idx: miss.append('dup ' + l); continue
            rs.append([sym, tg, wit]); idx[(sym, tg)].append(len(rs) - 1); c['add'] += 1
        elif act == 'replace':
            old, new = [s.strip() for s in sym.split(' -> ')]
            if (old, tg) not in idx: miss.append(l); continue
            for i in idx[(old, tg)]: rs[i] = [new, tg, wit or rs[i][2]]
            c['replace'] += 1
        elif act == 'rewitness':
            if (sym, tg) not in idx: miss.append(l); continue
            for i in idx[(sym, tg)]: rs[i][2] = wit
            c['rewitness'] += 1
        else: miss.append('unknown action ' + l)
    print(fn, dict(c), 'misses', len(miss)); [print('  MISS', m[:170]) for m in miss]
    if not miss: rows = [r for i, r in enumerate(rs) if i not in dele]
