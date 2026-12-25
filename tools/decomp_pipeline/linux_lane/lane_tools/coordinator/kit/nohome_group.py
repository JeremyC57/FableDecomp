#!/usr/bin/env python3
"""nohome_group.py FILE : (account C, 2026-12-25; kit/land_check.sh step 5) NOHOME_gained.txt with its `listed` lines grouped by copy.

FILE has one line `row<TAB>symbol<TAB>result` per copy and row. The rows of one unit (Option S thin rows, EH funclet rows) all list the unit's
copies, so a unit of 78 rows wrote 578 KB and stopped at the size guard of step 10 (C_KRAKEN_1). Lines whose result starts with `listed` and that
agree in symbol and result become one line, its first field the rows in file order, separated by commas. Every other line (STOP, booked) stays as
it is, one per row, in its place. Nothing is dropped: ungroup() gives the lines back."""
import sys

def group(lines):
    out, at = [], {}
    for l in lines:
        q = l.split('\t')
        if len(q) != 3 or not q[2].startswith('listed'): out.append(l); continue
        k = (q[1], q[2])
        if k in at: out[at[k]][0].append(q[0])
        else: at[k] = len(out); out.append([[q[0]], q[1], q[2]])
    return [l if isinstance(l, str) else ','.join(l[0]) + '\t' + l[1] + '\t' + l[2] for l in out]

def ungroup(lines):
    out = []
    for l in lines:
        q = l.split('\t')
        if len(q) == 3 and q[2].startswith('listed'): out += ['\t'.join((r, q[1], q[2])) for r in q[0].split(',')]
        else: out.append(l)
    return out

if __name__ == '__main__':
    p = sys.argv[1]; a = open(p, encoding='utf-8', errors='surrogateescape').read().splitlines(); b = group(a)
    if sorted(ungroup(b)) != sorted(a): sys.exit('nohome_group: %s does not come back from its groups; left as it was' % p)
    open(p, 'w', encoding='utf-8', errors='surrogateescape').write(''.join(l + '\n' for l in b))
    print('NOHOME_gained.txt: %d lines in %d (copies of one unit grouped)' % (len(a), len(b)))
