#!/usr/bin/env python3
"""ccl.py <src.cpp> <out.obj> [extra cl flags...]: compile one TU with VC7.1 exactly as verify_and_land does (/O2 /Oy /W3 + row
defines, FABLE_ROOT include tree), printing cl's output (the errors vland hides). Run from the repo root, lane env sourced, python3 -I -B."""
import sys, os, shutil
sys.path.insert(0, 'tools/decomp_pipeline')
import verify_and_land as V
from pathlib import Path
src, obj = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(); extra = sys.argv[3:]
flags = list(V.BASE_FLAGS) + extra
r = V.cl(['/nologo', '/c'] + flags + V.row_defines(flags) + [f'/Fo{obj}', str(src)], V.env())
print('rc', r.returncode); print((r.stdout or '') + (r.stderr or ''))
