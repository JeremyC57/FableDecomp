#!/usr/bin/env python3
"""lmap.py head.obj new.obj : print `old new` lines mapping each compiler-local $L label of HEAD to the new object's $L label at the same
place (storage class 3), for labels whose names differ. Used to build RENAME.tsv lines for renumbered jump-table labels.
(tools02f, PLAN3 G06-1) The place is (section key, value). A section's key is the external its COMDAT defines at value 0 (its leaf),
an associative COMDAT (selection 5, EH / unwind data) takes the key of the section it follows, and only a section with neither is keyed
by its index. Keying by the index alone mapped nothing once a port adds sections before the leaf (an Option S unit merge, 0x0074B2B0)."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # coordinator/objeq_rename.py (shared kit tools)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # a kit's own tools/ copy
from objeq_rename import coff
def assoc(p):
    # section number -> associated section number, from the section-definition aux records of selection 5
    d = open(p, 'rb').read(); _, nsec, _, psym, nsym, _, _ = struct.unpack_from('<HHIIIHH', d, 0); a = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; sec, cls, naux = struct.unpack_from('<h', d, o + 12)[0], d[o + 16], d[o + 17]
        if cls == 3 and naux == 1 and sec > 0 and struct.unpack_from('<I', d, o + 8)[0] == 0:
            num, sel = struct.unpack_from('<HB', d, o + 18 + 12)
            if sel == 5: a[sec] = num
        i += 1 + naux
    return a
def labs(p):
    secs, syms = coff(p); a = assoc(p); leaf = {}
    for s in syms.values():
        if s['sec'] > 0 and s['cls'] == 2 and s['value'] == 0 and not s['name'].startswith(('$', '.')): leaf.setdefault(s['sec'], s['name'])
    def key(k):
        seen = set()
        while k in a and k not in leaf and k not in seen: seen.add(k); k = a[k]
        return ('leaf', leaf[k]) if k in leaf else ('index', k)
    d = {}
    for s in syms.values():
        if s['name'].startswith('$L') and s['cls'] == 3: d[(key(s['sec']), s['value'])] = s['name']
    return d
h, n = labs(sys.argv[1]), labs(sys.argv[2])
for k, v in sorted(h.items()):
    if k in n and n[k] != v: print(f'{v}\t{n[k]}')
