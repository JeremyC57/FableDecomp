#!/usr/bin/env python3
"""trkov568.py <sandbox root> <rows dir>...: make <sandbox>/rebuild/src a symlink overlay of the repo's rebuild/src in which each
landed row whose address has a <rows dir>/<addr>.cpp is a real copy of that file (so naming_status reads the run's Leaf lines).
Only the directories on the way to an overlaid file are real; everything else is a symlink into the repo. Never writes the repo."""
import sys, os, shutil
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline'); os.chdir('/home/user/FableDecomp')
import naming_status as ns
R = '/home/user/FableDecomp'; root = sys.argv[1]; ent = ns.landed_rows()
over = {}
for d in sys.argv[2:]:
    for f in os.listdir(d):
        if f.endswith('.cpp') and len(f) == 12: over['rebuild/src/compiled/' + ent[f[:8]]['Source']] = os.path.join(d, f)
dst = os.path.join(root, 'rebuild/src')
if os.path.lexists(dst): raise SystemExit('exists: ' + dst + ' (use a fresh sandbox)')
def build(rel):
    real = os.path.join(R, rel); out = os.path.join(root, rel); os.makedirs(out, exist_ok=True)
    for n in os.listdir(real):
        r2 = rel + '/' + n
        if r2 in over: shutil.copy(over[r2], os.path.join(out, n)); continue
        if any(k.startswith(r2 + '/') for k in over): build(r2); continue
        p = os.path.join(out, n)
        if not os.path.lexists(p): os.symlink(os.path.join(real, n), p)
build('rebuild/src'); print('overlaid', len(over))
