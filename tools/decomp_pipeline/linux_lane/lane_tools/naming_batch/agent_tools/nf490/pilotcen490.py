#!/usr/bin/env python3
"""pilotcen490.py <dir> <addr:old:new | addr::> ...: no-lock VC7.1 census of pilot sources <dir>/<a>.cpp (R488-2 / R488-4). Compiles the
HEAD source (tag PH) and the pilot (tag PN) with the row's catalog flags (nf.compile_one), then objsec HEAD v pilot under the self rename
old=new (none for a field-move-only pilot) -> <dir>/PILOT.tsv (address, objsec verdict, last lines). A census: never a landing."""
import sys, os, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
OBJSEC = '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/agent_tools/nf314/objsec.py'
d = sys.argv[1]; out = []
for spec in sys.argv[2:]:
    a, old, new = (spec.split(':', 2) + ['', ''])[:3]
    r = []
    for tag, p in (('PH', str(nf.src_of(a))), ('PN', os.path.abspath(d + '/%s.cpp' % a))):
        st, leaf, fl, obj, wd = nf.compile_one(a, p, tag); r.append((st, obj))
        print(a, tag, getattr(st, 'name', st), obj.exists(), flush=True)
    if not (r[0][1].exists() and r[1][1].exists()): out.append('%s\tNO_OBJ\t%s' % (a, r)); continue
    args = ['python3', OBJSEC, str(r[0][1]), str(r[1][1])] + (['%s=%s' % (old, new)] if old else [])
    o = subprocess.run(args, capture_output=True, text=True).stdout.strip().splitlines()
    v = 'ALL_EQ' if any('ALL_EQ' in l for l in o) else 'DIFF'
    out.append('%s\t%s\t%s' % (a, v, ' / '.join(o[-4:])[:600]))
open(d + '/PILOT.tsv', 'w').write('address\tobjsec\tdetail\n' + '\n'.join(out) + '\n'); print('\n'.join(out))
