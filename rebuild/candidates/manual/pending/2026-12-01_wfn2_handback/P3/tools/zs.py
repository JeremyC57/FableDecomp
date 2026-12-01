#!/usr/bin/env python3
"""zs.py <src.cpp> [overlay dir]: VC7.1 /Zs syntax check of one source with verify_and_land's include set (FABLE_ROOT as set by
env.sh; set it to work/rsroot), the row's directory on the include path as vland compiles it; prints the compiler's diagnostics."""
import sys, os
if len(sys.argv) > 2: os.environ['FABLE_HDR_OVERLAY'] = sys.argv[2]
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline'); argv0 = sys.argv; sys.argv = ['x']
import verify_and_land as V
sys.argv = argv0
r = V.cl(['/nologo', '/Zs', '/W3', '/O2', '/Oy', sys.argv[1]], V.env())
print('\n'.join(l for l in (r.stdout + r.stderr).splitlines() if l.strip())[:6000]); print('RC', r.returncode)
