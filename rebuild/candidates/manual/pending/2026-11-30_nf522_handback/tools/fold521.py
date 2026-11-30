#!/usr/bin/env python3
"""fold521.py <status.tsv>: per line, is binder_spelling / target_self_pdb an exact name in Ego_r / FableWin / Ego_d sets (sets: r,w,d)."""
import sys
sets = {}
def load(path, col, tag):
    for l in open(path, encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        q = l.rstrip('\n').split('\t')
        if len(q) > col: sets.setdefault(q[col], set()).add(tag)
load('ghidra_out/egor_pdb_names.tsv', 1, 'r'); load('ghidra_out/fablewin_pdb_names.tsv', 1, 'w'); load('ghidra_out/egod_carved_names.tsv', 0, 'd')
addr = {}
for path, tag in (('ghidra_out/egor_pdb_names.tsv','r'), ('ghidra_out/fablewin_pdb_names.tsv','w')):
    for l in open(path, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1: addr.setdefault(q[1], set()).add(q[0])
for l in list(open(sys.argv[1]))[1:]:
    q = l.rstrip('\n').split('\t')
    b, t = q[4], q[2]
    print(q[0], ''.join(sorted(sets.get(b, ()))) or '-', ','.join(sorted(addr.get(b, ()))) or '-', ''.join(sorted(sets.get(t, ()))) or '-', sep='\t')
