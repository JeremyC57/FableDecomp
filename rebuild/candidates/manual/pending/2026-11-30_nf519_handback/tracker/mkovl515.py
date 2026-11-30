#!/usr/bin/env python3
"""mkovl515.py <overlay dir> <catalog.tsv or -> <descriptive.tsv or -> <batch dir>...: NF515. mkovl504.py (catalog lines first, then rows,
SELF_SYMBOLS, TABLE_CHANGES, DATUM_WITNESSES, EINIT_THUNKS), then the hand-back DESCRIPTIVE.tsv `delete` lines applied to a copy of
rebuild/oracles/descriptive_names.tsv in the overlay (a line is removed only when its address AND symbol match; a miss is an error)."""
import os, sys, subprocess, shutil
O, catf, desc, batches = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
here = os.path.dirname(os.path.abspath(__file__))
r = subprocess.run(['python3', here + '/mkovl504.py', O, catf] + batches, capture_output=True, text=True); print(r.stdout.strip()); print(r.stderr.strip())
if desc != '-':
    src = '/home/user/FableDecomp/rebuild/oracles/descriptive_names.tsv'; dst = O + '/rebuild/oracles/descriptive_names.tsv'
    L = open(src, encoding='utf-8').read().split('\n'); dele = []
    for l in open(desc).read().splitlines()[1:]:
        q = l.split('\t')
        if q and q[0] == 'delete': dele.append((q[1].lower(), q[2]))
    out, hit = [], set()
    for l in L:
        f = l.split('\t')
        if len(f) > 1 and (f[0].lower(), f[1]) in dele: hit.add((f[0].lower(), f[1])); continue
        out.append(l)
    miss = [d for d in dele if d not in hit]
    assert not miss, ('descriptive delete misses', miss)
    open(dst, 'w', encoding='utf-8').write('\n'.join(out)); print('descriptive deletes', len(hit), 'of', len(dele))
