#!/usr/bin/env python3
"""order_test.py OUT SYMBOL OBJ_A OBJ_B : link the two objects in both orders (/FORCE:MULTIPLE,UNRESOLVED /MAP /OPT:NOREF) and report
which object the map gives for SYMBOL: the evidence for the census's 'first pick-any definer is kept' rule."""
import sys, os, subprocess, re
from pathlib import Path
ROOT = os.environ['FABLE_ROOT']; sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
import verify_and_land as V
out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True); sym = sys.argv[2]; objs = sys.argv[3:5]
e = V.toolset_env(V.env()); e.pop('LINK', None)
for tag, seq in (('AB', objs), ('BA', objs[::-1])):
    mp = out / (tag + '.map')
    args = ['/nologo', '/DLL', '/NOENTRY', '/FORCE:MULTIPLE', '/FORCE:UNRESOLVED', '/OPT:NOREF', '/OPT:NOICF', '/MAP:' + (V.wpath(str(mp)) if V.WINE else str(mp)), '/out:' + (V.wpath(str(out / (tag + '.dll'))) if V.WINE else str(out / (tag + '.dll')))]
    cmd = ([V.WINE] if V.WINE else []) + [str(V.VC / 'bin' / 'link.exe')] + V.tool_args(args) + [V.wpath(o) if V.WINE else o for o in seq]
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', env=e)
    line = [l for l in open(mp, errors='replace').read().splitlines() if (' ' + sym + ' ') in l]
    print(tag, 'order', ' '.join(Path(o).stem for o in seq), '->', (line[0].split()[-1] if line else 'NOT IN MAP'), '| rc', r.returncode)
