#!/usr/bin/env python3
"""tail_link.py OUT BOUNDARY_ADDR : the subset link that completes a salvaged full link. Objects: every census object at or after
BOUNDARY_ADDR (address order), plus every earlier definer of a symbol in PICKANY_DIFF.strong.tsv that also has a definer at or after
the boundary. Same link as link_all.py (link.exe /DLL /NOENTRY /FORCE:UNRESOLVED, response file, address order); stdout goes straight
to OUT/link.log."""
import sys, os, subprocess
from pathlib import Path
FL = os.environ['FL']; ROOT = os.environ['FABLE_ROOT']; sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
import verify_and_land as V
out = Path(sys.argv[1]).resolve(); out.mkdir(parents=True, exist_ok=True); B = sys.argv[2].lower()
allo = sorted(f[:-4] for f in os.listdir(Path(FL, 'obj')) if f.endswith('.obj'))
tail = {a for a in allo if a >= B}; need = set(tail); nsym = 0
for l in open(Path(FL, 'PICKANY_DIFF.strong.tsv')).read().splitlines()[1:]:
    q = l.split('\t'); defs = [x.split(':')[0] for x in q[3].split()]
    if any(d in tail for d in defs): need.update(defs); nsym += 1
objs = [str(Path(FL, 'obj', a + '.obj')) for a in sorted(need)]
open(out / 'objs.txt', 'w').write('\n'.join(objs) + '\n')
rsp = out / 'link.rsp'
open(rsp, 'w').write('\r\n'.join('"%s"' % V.wpath(o) if V.WINE else '"%s"' % o for o in objs) + '\r\n')
e = V.toolset_env(V.env()); e.pop('LINK', None)
args = ['/nologo', '/DLL', '/NOENTRY', '/FORCE:UNRESOLVED', f'/out:{out / "tail.dll"}']
cmd = ([V.WINE] if V.WINE else []) + [str(V.VC / 'bin' / 'link.exe')] + V.tool_args(args) + ['@' + (V.wpath(str(rsp)) if V.WINE else str(rsp))]
print('tail objects', len(tail), 'strong symbols reaching the tail', nsym, 'objects linked', len(objs), flush=True)
with open(out / 'link.log', 'w') as lf: r = subprocess.run(cmd, stdout=lf, stderr=subprocess.STDOUT, env=e)
print('rc=%d' % r.returncode)
