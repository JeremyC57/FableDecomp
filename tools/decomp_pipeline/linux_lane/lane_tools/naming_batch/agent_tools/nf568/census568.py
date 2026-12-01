#!/usr/bin/env python3
"""census568.py <outdir> <addr...>: HEAD (landed source) VC7.1 compile of each census row (no locks: census objects), object copied to
<outdir>/<addr>.obj; prints the grade and the external symbols matching CCreatureAction_PlayAnimation."""
import sys, os, shutil, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
out = sys.argv[1]; os.makedirs(out, exist_ok=True)
for a in sys.argv[2:]:
    st, leaf, fl, obj, wd = nf.compile_one(a, nf.src_of(a), 'C')
    ok = obj.exists()
    if ok: shutil.copy(obj, '%s/%s.obj' % (out, a))
    syms = sorted(s for s in nf.ext_syms(obj) if 'PlayAnimation@@QAE@' in s) if ok else ['NOOBJ']
    print(a, getattr(st, 'name', st), ' '.join(syms), flush=True)
    subprocess.run(['python3', '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py', nf.A.as_posix(), str(wd)], capture_output=True)
