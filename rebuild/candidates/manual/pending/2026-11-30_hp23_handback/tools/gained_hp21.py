#!/usr/bin/env python3
"""gained_hp21.py <objcmp.txt>...: every DEF an objcmp2 report shows gained (`- -> kind`), with the PDB name sets holding it (egor /
fablewin / egod carved) or `std` for an STLport internal. Text only (name files)."""
import sys
sets = {}
for tag, p, col in (('egor', 'ghidra_out/egor_pdb_names.tsv', 1), ('fablewin', 'ghidra_out/fablewin_pdb_names.tsv', 1), ('egod', 'ghidra_out/egod_carved_names.tsv', 0)):
    s = set()
    for l in open(p, encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) > col: s.add(c[col])
    sets[tag] = s
for f in sys.argv[1:]:
    for l in open(f):
        if not l.startswith('DEF ') or ' - -> ' not in l: continue
        n = l.split()[1]; ins = [t for t, s in sets.items() if n in s]
        std = '@std@@' in n
        print(f.split('/')[-1], n[:150], ','.join(ins) or ('std' if std else 'NONE'), sep='\t')
