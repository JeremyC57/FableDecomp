#!/usr/bin/env python3
"""gained528.py (gained526 with the binding leg reading rec 'names', a list) <rec.json> <objH> <objN> [...pairs]: RHP8-6 second clause. DEF symbols the new object gains over HEAD (llvm-nm), each matched
against every rec entry's self / self_leaf / spellings: a hit names a landed row that defines or binds the gained symbol."""
import json, sys, subprocess, collections
rec = json.load(open(sys.argv[1]))
idx = collections.defaultdict(set)
for a, r in rec.items():
    for k in ('self', 'self_leaf'):
        if r.get(k): idx[r[k]].add(a + ':' + k)
    for s in r.get('names', []): idx[s].add(a + ':binding')
def defs(o):
    out = subprocess.run(['llvm-nm', o], capture_output=True, text=True).stdout
    return {l.split()[-1] for l in out.splitlines() if len(l.split()) >= 3 and l.split()[1] in 'TDBR'}
args = sys.argv[2:]
for i in range(0, len(args), 2):
    h, n = args[i], args[i + 1]
    g = sorted(defs(n) - defs(h))
    for s in g: print(n.split('/')[-1], 'GAINED', s, ' '.join(sorted(idx.get(s, ()))) or '-')
