#!/usr/bin/env python3
"""lmap.py head.obj new.obj : print `old new` lines mapping each compiler-local $L label of HEAD to the new object's $L label at the same
section and value (storage class 3), for labels whose names differ. Used to build RENAME.tsv lines for renumbered jump-table labels."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # coordinator/objeq_rename.py (shared kit tools)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # a kit's own tools/ copy
from objeq_rename import coff
def labs(p):
    secs, syms = coff(p); d = {}
    for s in syms.values():
        if s['name'].startswith('$L') and s['cls'] == 3: d[(s['sec'], s['value'])] = s['name']
    return d
h, n = labs(sys.argv[1]), labs(sys.argv[2])
for k, v in sorted(h.items()):
    if k in n and n[k] != v: print(f'{v}\t{n[k]}')
