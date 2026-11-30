#!/usr/bin/env python3
"""gained518.py <rec.json> <gained.txt...>: for each gained defined symbol: in which PDB name set(s) (egor / fablewin / egod), std, and the
landed rows whose self_leaf (rec dump) is that symbol. Prints symbol<TAB>sets<TAB>std<TAB>landed_selves."""
import json, sys
R = '/home/user/FableDecomp/ghidra_out/'
sets = {}
for k, f in (('egor', 'egor_pdb_names.tsv'), ('fablewin', 'fablewin_pdb_names.tsv'), ('egod', 'egod_carved_names.tsv')):
    s = set()
    for l in open(R + f, encoding='utf-8', errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('?'): s.add(x)
    sets[k] = s
rec = json.load(open(sys.argv[1])); bys = {}
for a, x in rec.items():
    if x.get('landed') == 'y' and x.get('self_leaf'): bys.setdefault(x['self_leaf'], []).append(a)
for g in sys.argv[2:]:
    for s in open(g).read().split():
        if s.startswith(('$', '.')) or s.startswith('??_C@'): continue
        st = ','.join(k for k in sets if s in sets[k]) or '-'
        print('%s\t%s\t%s\t%s\t%s' % (g.split('/')[-1][3:11], s, st, 'std' if '@std@@' in s else '-', ','.join(bys.get(s, [])) or '-'))
