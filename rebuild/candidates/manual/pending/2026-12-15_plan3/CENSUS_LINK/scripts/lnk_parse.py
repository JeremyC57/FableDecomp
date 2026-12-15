#!/usr/bin/env python3
"""lnk_parse.py OUT.tsv SOURCE=FILE ... : LNK2005 lines (salvaged memory text or a link.log) -> one line per (symbol, object, first
definer) with the source each came from; then per symbol the definers, checked against the strong list."""
import re, sys, collections
pat = re.compile(r'([0-9a-f]{8})\.obj : error LNK2005: (?:".*?" \((\S+)\)|([^\s"]+)) already defined in ([0-9a-f]{8})\.obj')   # C++ ("undecorated" (decorated)) or C (bare)
out = sys.argv[1]; trip = collections.defaultdict(set)
for arg in sys.argv[2:]:
    src, f = arg.split('=', 1)
    for l in open(f, 'rb').read().decode('latin1').splitlines():
        for m in pat.finditer(l): trip[(m.group(1), m.group(2) or m.group(3), m.group(4))].add(src)
st = {}
FL = out.rsplit('/', 1)[0]
import os
for l in open(os.environ['FL'] + '/PICKANY_DIFF.strong.tsv').read().splitlines()[1:]:
    q = l.split('\t'); st[q[0]] = q
with open(out, 'w') as f:
    f.write('symbol\tobject\talready_defined_in\tsource\tin_strong_list\n')
    for (o, s, d), srcs in sorted(trip.items(), key=lambda x: (x[0][1], x[0][0])):
        f.write('%s\t%s\t%s\t%s\t%s\n' % (s, o, d, '+'.join(sorted(srcs)), 'y' if s in st else 'n'))
syms = {s for _, s, _ in trip}
print('LNK2005 lines', len(trip), 'symbols', len(syms), 'in strong list', len(syms & set(st)), 'strong-list symbols not reported', len(set(st) - syms))
by = collections.Counter('+'.join(sorted(v)) for v in trip.values()); print(dict(by))
