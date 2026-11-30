#!/usr/bin/env python3
"""stale3.py <out.txt>: HP27 item 3 freshness. (1) every census row whose landed source or test is newer than its xr JSON (rv/work/i3/xr), to
recompile; (2) repo rebuild/include entries (top level, engine/, stlport/) missing from / extra in the inc_headm mirror; (3) the mirror's two
real files v the repo copies. Writes the stale row list to <out.txt>, prints counts. Repo root."""
import os, re, sys, filecmp
A = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28'; R = '/home/user/FableDecomp'
bc = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8', errors='replace').read(); ent = {}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if 'Address' in d and 'Source' in d: ent[d['Address'].lower()] = d
xd = A + '/rv/work/i3/xr'; stale = []
for f in sorted(os.listdir(xd)):
    a = f[:-5]; d = ent.get(a)
    if not d: stale.append((a, 'not_in_catalog')); continue
    t = os.path.getmtime(xd + '/' + f)
    for p in [R + '/rebuild/src/compiled/' + d['Source']] + ([R + '/rebuild/tests/' + d['TestSource']] if d.get('TestSource') else []):
        if os.path.exists(p) and os.path.getmtime(p) > t: stale.append((a, os.path.relpath(p, R))); break
open(sys.argv[1], 'w').write(''.join('%s\n' % a for a, _ in stale))
print('xr', len(os.listdir(xd)), 'stale', len(stale), stale[:10])
M = A + '/work/inc_headm'
for sub in ('', 'engine', 'stlport'):
    r = set(os.listdir(os.path.join(R, 'rebuild/include', sub))); m = set(os.listdir(os.path.join(M, sub)))
    print('include/%s: repo-only %s mirror-only %s' % (sub, sorted(r - m)[:10], sorted(m - r)[:10]))
for h in ('engine/NPlayerGui_CDrawDamage.h', 'engine/NPlayerGui_CDrawHighlightingTargetingCursor.h'):
    print(h, 'mirror == repo' if filecmp.cmp(M + '/' + h, R + '/rebuild/include/' + h, shallow=False) else 'MIRROR DIFFERS')
