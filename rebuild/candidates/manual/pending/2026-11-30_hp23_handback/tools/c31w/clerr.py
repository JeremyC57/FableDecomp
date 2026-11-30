# clerr.py <src.cpp> <outdir> [flags...]: one VC7.1 compile of a saved row source with verify_and_land's base flags + row defines + flags,
# FABLE_ROOT include tree; prints the compiler's error lines (no object kept beyond outdir). Repo root, lane env, python3 -I -B.
import sys, os, subprocess
sys.path.insert(0, 'tools/decomp_pipeline')
import verify_and_land as V
from pathlib import Path
src, outd = sys.argv[1], sys.argv[2]; fl = sys.argv[3:]
e = V.env(); obj = Path(outd) / 'clerr.obj'
args = ['/nologo', '/c'] + V.BASE_FLAGS + fl + V.row_defines(V.BASE_FLAGS + fl) + [f'/Fo{obj}', src]
try:
    r = subprocess.run(([V.WINE] if V.WINE else []) + [str(V.CL_EXE)] + V.tool_args(args), capture_output=True, text=True, errors='replace', env=e, timeout=850)
    out = (r.stdout or '') + (r.stderr or '')
except subprocess.TimeoutExpired: out = 'CL_TIMEOUT 850 s'
lines = [l for l in out.splitlines() if 'error' in l or 'TIMEOUT' in l]
print(len(lines), 'error lines'); print('\n'.join(l.split('\\')[-1][:250] for l in lines[:6]))
