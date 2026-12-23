#!/usr/bin/env python3
"""vtg_head.py: vtgate2 on the objects of HEAD's own row texts for every row of tmp/vtg/ whose gate is BAD (repository headers only) -> tmp/vtg/<row>.head"""
import contextlib, glob, io, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.argv = sys.argv[:1]; import cc
R = os.environ['S'] + '/research/C5'; W = os.environ['FABLE_ROOT']; os.environ.pop('FABLE_HDR_OVERLAY', None)
for f in sorted(glob.glob(R + '/tmp/vtg/*.txt')):
    a = os.path.basename(f)[:-4]
    if 'GATE2 BAD' not in open(f).read(): continue
    q = R + '/tmp/try/%s.cpp' % a; open(q, 'w').write(open(glob.glob(W + '/rebuild/src/compiled/%s/%s/*_%s.cpp' % (a[:2], a[2:4], a))[0], errors='replace', newline='').read())
    with contextlib.redirect_stdout(io.StringIO()): r = cc.one(q)
    t = subprocess.run(['nice', '-n', '15', sys.executable, W + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py', R + '/tmp/obj/%s/%s.obj' % (a, a)], capture_output=True, text=True, env=dict(os.environ, W=W)).stdout
    open(R + '/tmp/vtg/%s.head' % a, 'w').write(t)
