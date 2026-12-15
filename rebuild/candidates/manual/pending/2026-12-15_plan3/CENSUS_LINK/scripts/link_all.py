#!/usr/bin/env python3
"""link_all.py OUT : one VC7.1 link (link.exe /DLL /NOENTRY /FORCE:UNRESOLVED, as c32x/work/lnk.py) of every census object in $FL/obj, in
address order, through a response file. Writes OUT/link.log, OUT/objs.txt (the link order)."""
import sys, os, subprocess
from pathlib import Path
FL = os.environ['FL']; ROOT = os.environ['FABLE_ROOT']; sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
import verify_and_land as V
out = Path(sys.argv[1]).resolve(); out.mkdir(parents=True, exist_ok=True)
objs = sorted(str(Path(FL, 'obj', f).resolve()) for f in os.listdir(Path(FL, 'obj')) if f.endswith('.obj'))
open(out / 'objs.txt', 'w').write('\n'.join(objs) + '\n')
rsp = out / 'link.rsp'
open(rsp, 'w').write('\r\n'.join('"%s"' % V.wpath(o) if V.WINE else '"%s"' % o for o in objs) + '\r\n')
e = V.toolset_env(V.env()); e.pop('LINK', None)
args = ['/nologo', '/DLL', '/NOENTRY', '/FORCE:UNRESOLVED', f'/out:{out / "all.dll"}']
cmd = ([V.WINE] if V.WINE else []) + [str(V.VC / 'bin' / 'link.exe')] + V.tool_args(args) + ['@' + (V.wpath(str(rsp)) if V.WINE else str(rsp))]
r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', env=e, timeout=7200)
txt = (r.stdout or '') + (r.stderr or ''); open(out / 'link.log', 'w').write(txt)
dup = [l for l in txt.splitlines() if 'LNK2005' in l or 'LNK1169' in l]
print(f'rc={r.returncode} objects={len(objs)} LNK2005/LNK1169 lines={len(dup)}')
