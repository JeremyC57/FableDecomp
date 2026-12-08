#!/usr/bin/env python3
"""cc.py <src.cpp> <out.obj> [flags...] -- compile only (no grading), verifier base flags + extra; FABLE_HDR_OVERLAY honoured."""
import sys, os
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
src, out = Path(sys.argv[1]), Path(sys.argv[2]); extra = sys.argv[3:]
work = out.parent; work.mkdir(parents=True, exist_ok=True)
tmp = work / (out.stem + '_cc.cpp'); tmp.write_text(V.vc71(src.read_text(encoding='utf-8')), encoding='utf-8')
cp = V.cl(["/nologo", "/c"] + V.BASE_FLAGS + extra + [f"/Fo{out}", str(tmp)], V.env())
print('OK' if out.exists() else 'FAIL', out); 
if not out.exists(): print(cp.stdout[-2000:], cp.stderr[-1000:])
