#!/usr/bin/env python3
"""closure.py <inc> <out_rows.txt> <header rel path...>: headers under <inc> that include any given header (transitively, by
#include text), then every landed row whose source or test includes one of them. Writes the row addresses; prints counts."""
import sys, os, re
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
inc, out, targets = argv[0], argv[1], set(argv[2:])
inc_re = re.compile(r'#\s*include\s*[<"]([^">]+)[">]')
hdrs = {}
for root, _, files in os.walk(inc):
    for f in files:
        p = os.path.join(root, f); rel = os.path.relpath(p, inc)
        try: hdrs[rel] = set(inc_re.findall(open(p, encoding='utf-8', errors='replace').read()))
        except Exception: pass
clos = set(targets); ch = True
while ch:
    ch = False
    for h, incs in hdrs.items():
        if h not in clos and incs & clos: clos.add(h); ch = True
rows = []
for a, e in ns.landed_rows().items():
    for k, base in (('Source', 'rebuild/src/compiled/'), ('TestSource', 'rebuild/tests/')):
        if e.get(k) and os.path.exists(base + e[k]):
            if set(inc_re.findall(open(base + e[k], encoding='utf-8', errors='replace').read())) & clos: rows.append(a); break
open(out, 'w').write('\n'.join(sorted(rows)) + '\n'); print('headers', len(clos), 'rows', len(rows))
