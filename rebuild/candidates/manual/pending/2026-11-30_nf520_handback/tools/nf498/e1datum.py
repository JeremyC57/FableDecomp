#!/usr/bin/env python3
"""NF498 item 7: for each `_$E1` / `_$E2` shared-name address, is the catalog label's datum X a PDB proc name
`dynamic initializer for 'X'` / `dynamic atexit destructor for 'X'` in Ego_r / FableWin (obj_functions proc names)?
usage: e1datum.py <rec.json> <out.tsv>"""
import json, re, collections, sys
R = '/home/user/FableDecomp'
rec = json.load(open(sys.argv[1]))
pn = {'ER': collections.defaultdict(set), 'FW': collections.defaultdict(set)}
for fn, tag in (('egor_obj_functions.tsv', 'ER'), ('fablewin_obj_functions.tsv', 'FW')):
    for l in open(R + '/ghidra_out/' + fn, encoding='utf-8', errors='replace'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 5:
            m = re.search(r"`dynamic (initializer|atexit destructor) for '(.*)''$", f[5])
            if m: pn[tag][m.group(1)].add(m.group(2).split('::')[-1])
res = collections.Counter(); out = []
for tag, kind in (('shared name (485', 'initializer'), ('shared name (65 ', 'atexit destructor')):
    for t, r in sorted(rec.items()):
        if not str(r.get('fix', '')).startswith(tag): continue
        cat = r['catalog']
        m = re.search(r"`dynamic (?:initializer|atexit destructor) for '(.*?)''", cat) or re.search(r"_static_init::(\S+)", cat) \
            or re.search(r"(?:AtexitDtor|Dtor|Init)_\w*?_(?:at_)?([A-Za-z]\w+)", cat)
        x = m.group(1) if m else ''
        x = re.sub(r"_[0-9a-fA-F]{6,8}$", "", x.split('::')[-1])
        if not x or re.search(r"^g_C\w+_[0-9a-f]+|^\$?E\d$|^_\$E", x):
            v = 'stand-in or no label'
        else:
            e, f = x in pn['ER'][kind], x in pn['FW'][kind]
            v = 'both' if e and f else ('one' if e or f else 'neither')
        res[(kind, v)] += 1; out.append((t, kind, x or '-', v, cat[:90]))
for k in sorted(res): print(k, res[k])
open(sys.argv[2], 'w').write('address\tkind\tdatum\tpdb_proc_name_sets\tcatalog\n' + ''.join('\t'.join(o) + '\n' for o in out))
