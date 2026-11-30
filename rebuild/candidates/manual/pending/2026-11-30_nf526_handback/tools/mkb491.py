#!/usr/bin/env python3
"""mkb491.py (= mkb489 with one line per address in rows / renames / selfren / UNITS: a multi-position row is one spec line per position)
mkb489.py <batch> <spec.tsv> <gen dir> <unit...>: batches/<batch>/ for a self-retype pilot from sr489.py output: rows/<a>.cpp
(generated), orig/rows + orig/tests (repo copies by catalog address), rows.txt, renames.tsv (address, old, new, target = the unit's self,
one line per row: the self's own rename and each caller's callee rename), selfren.tsv (the self rows), UNITS.tsv_in (address, unit),
route.txt. A unit whose every row was generated is taken; otherwise none of it. Claims no locks (precheck first, then lock.sh)."""
import sys, os, csv, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b, specf, g = sys.argv[1:4]; want = set(sys.argv[4:]); B = W + '/batches/' + b
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence'): os.makedirs(B + '/' + d, exist_ok=True)
spec = [r for r in csv.reader(open(specf), delimiter='\t') if r and r[0] in want]
units = {}
for r in spec: units.setdefault(r[0], []).append(r)
rows, ren, sren, un = [], [], [], []
for u, rs in sorted(units.items()):
    if not all(os.path.exists(g + '/rows/%s.cpp' % r[1]) for r in rs): print('SKIP unit', u, '(a row was not generated)'); continue
    for unit, a, role, old, new, change, pos, nt, src in rs:
        shutil.copy(g + '/rows/%s.cpp' % a, B + '/rows/%s.cpp' % a); shutil.copy(str(nf.src_of(a)), B + '/orig/rows/%s.cpp' % a)
        t = nf.test_of(a)
        if t and t.exists(): shutil.copy(str(t), B + '/orig/tests/%s_test.cpp' % a)
        rows.append(a); ren.append((a, old, new, unit)); un.append((a, unit))
        if role == 'self': sren.append((a, old, new))
def dd(x):
    s = set(); o = []
    for y in x:
        if y not in s: s.add(y); o.append(y)
    return o
rows, ren, sren, un = dd(rows), dd(ren), dd(sren), dd(un)
open(B + '/rows.txt', 'w').write(''.join(a + '\n' for a in rows))
open(B + '/renames.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in ren))
open(B + '/selfren.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in sren))
open(B + '/UNITS.tsv_in', 'w').write(''.join('\t'.join(x) + '\n' for x in un))
open(B + '/route.txt', 'w').write('self retype (SELF_EDIT_CLASSES signature_unique, pdb_sets both: the landed self\'s parameter / return type is a stand-in where the one PDB overload names the real type); the self\'s declaration and definition take the PDB type and every landed caller of the old spelling (compiled census) moves with it (unit rule); sr491 generator (NF491)')
print(b, 'rows', len(rows), 'units', len({u for _, u in un}))
