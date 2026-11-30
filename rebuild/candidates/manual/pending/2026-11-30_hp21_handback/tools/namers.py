#!/usr/bin/env python3
"""namers.py <out.tsv> <addr=Class::Member> ...: RHP8-6 definer-link set. Landed rows other than the self whose text names the new
self's class and member as words (comments stripped): the rows that could define the member too. Repo root, python3 -I -B."""
import sys, re
sys.path.insert(0, 'tools/decomp_pipeline'); out = sys.argv[1]; specs = sys.argv[2:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows(); T = {}
for a, e in ent.items():
    try: T[a] = re.sub(r'//[^\n]*', '', open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read())
    except OSError: pass
o = open(out, 'w'); o.write('self\tmember\tn\trows\n')
for sp in specs:
    a, cm = sp.split('='); C, M = cm.split('::')
    rs = sorted(r for r, t in T.items() if r != a and re.search(r'\b' + re.escape(C) + r'\b', t) and re.search(r'\b' + re.escape(M) + r'\b', t))
    o.write(f'{a}\t{cm}\t{len(rs)}\t{",".join(rs) or "-"}\n')
