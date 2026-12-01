#!/usr/bin/env python3
"""hobj568.py <tag> <addr...>: HEAD-source objects of rows I do not change (no lock needed: nothing is written to the repo), for link
controls: nf.compile_one on the repo source -> work/hobj_<tag>/<addr>.obj; log work/hobj_<tag>.log (parity status, leaf)."""
import sys, os, shutil, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
tag, addrs = sys.argv[1], sys.argv[2:]
out = nf.W / ('hobj_' + tag); out.mkdir(exist_ok=True); log = open(nf.W / ('hobj_%s.log' % tag), 'w')
for a in addrs:
    st, leaf, fl, obj, wd = nf.compile_one(a, nf.src_of(a), 'HO' + tag)
    if obj.exists(): shutil.copy(obj, out / (a + '.obj'))
    print(a, st, leaf, ' '.join(fl), file=log); log.flush()
    subprocess.run(['python3', str(nf.R / 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py'), str(nf.A), str(wd)], capture_output=True)
print('HOBJ_DONE', file=log)
