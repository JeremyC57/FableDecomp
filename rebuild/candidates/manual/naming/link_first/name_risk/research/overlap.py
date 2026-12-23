#!/usr/bin/env python3
"""overlap.py ACCOUNT [RS3 RS5 ...]: which ready patches (RS2: finished files in rows/ and headers/) of the research folders touch a row or shared header another account has claimed.
Run from the repo root before every kit. The newest claim of a row or header wins; claims may hold comma lists. Exit 1 when something overlaps."""
import os, re, sys
me = sys.argv[1]; which = sys.argv[2:] or ['RS2', 'RS3', 'RS5', 'RS6']; here = os.path.dirname(os.path.abspath(__file__)); own = {}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv', errors='replace'):
    f = l.rstrip('\n').split('\t')
    if len(f) < 5: continue
    for k in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', f[2]): own[k.lower()] = (f[1], f[4])
    for k in re.findall(r'[\w./]+\.h\b', f[2]): own[k.split('/')[-1].lower()] = (f[1], f[4])
assert sum(len(k) == 8 for k in own) > 1000, 'claims not read'
n = 0; print('research\tkind\tkey\theld_by\tpatch')
for r in which:
    seen = {}; files = 0
    for d, _, fs in os.walk(os.path.join(here, r)):
        if '/for_' in d: continue
        for f in fs:
            if not f.endswith(('.diff', '.patch')): continue
            for m in re.findall(r'^\+\+\+ b/(\S+)', open(os.path.join(d, f), errors='replace').read(), re.M):
                files += 1; q = re.search(r'_([0-9a-fA-F]{8})\.cpp$', m)
                k = m.split('/')[-1].lower() if m.endswith('.h') else q and q[1].lower()
                if k: seen.setdefault(k, set()).add(os.path.relpath(os.path.join(d, f), here))
    for sub in ('rows', 'headers') if r == 'RS2' else ():   # whole files instead of patches
        for d, _, fs in os.walk(os.path.join(here, r, sub)):
            for f in fs:
                q = re.search(r'([0-9a-fA-F]{8})\.cpp$', f); k = f.lower() if f.endswith('.h') else q and q[1].lower()
                if k: files += 1; seen.setdefault(k, set()).add(os.path.relpath(os.path.join(d, f), here))
    assert files, 'no patch found in ' + r
    for k in sorted(seen):
        if k in own and own[k][1] == 'claimed' and own[k][0] != me:
            n += 1; print(r, 'header' if k.endswith('.h') else 'row', k, own[k][0], ','.join(sorted(seen[k])), sep='\t')
sys.exit(1 if n else 0)
