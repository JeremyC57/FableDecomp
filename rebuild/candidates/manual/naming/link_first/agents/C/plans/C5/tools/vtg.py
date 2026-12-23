#!/usr/bin/env python3
"""vtg.py [FAMILY...]: the proven rows (tmp/done, status OK or OKL in tmp/batch.tsv) of the families IPRIM and COMP: compiled with blocks/ in front, then vtgate2.py on every object.
Writes tmp/vtg_<row>.txt (gate output) and prints one summary line per object."""
import contextlib, io, os, re, subprocess, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv[1:] or ['IPRIM', 'COMP', 'PMAN']; sys.argv = sys.argv[:1]
import cc, claims
import lists; ns = vars(lists)
R = os.environ['S'] + '/research/C5'; W = os.environ['FABLE_ROOT']; os.environ['FABLE_HDR_OVERLAY'] = R + '/blocks'; os.makedirs(R + '/tmp/vtg', exist_ok=True)
rows = []
for l in open(R + '/tmp/batch.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[5] in ('OK', 'OKL') and not claims.holder(q[0]):
        f = {ns['fam'](x.split(' ')[0]) for x in q[3].split('; ') if ' right' in x and x.split(' ')[0] in ns['names']}
        if f & set(A): rows.append((sorted(f)[0], q[0], q[5]))
print(len(rows), collections.Counter(x[0] for x in rows), flush=True)
for f, a, st in sorted(rows):
    with contextlib.redirect_stdout(io.StringIO()): r = cc.one(R + '/tmp/done/%s.cpp' % a)
    import shutil; shutil.copy(R + '/tmp/obj/%s/%s.obj' % (a, a), R + '/tmp/vtg/%s.obj' % a)
    t = subprocess.run(['nice', '-n', '15', sys.executable, W + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py', R + '/tmp/obj/%s/%s.obj' % (a, a)], capture_output=True, text=True, env=dict(os.environ, W=W)); o = t.stdout + t.stderr[-600:]
    open(R + '/tmp/vtg/%s.txt' % a, 'w').write(o); L = o.strip().split('\n'); print(f, a, st, r[1], '|', L[-1][:150], '|', sum(' BAD' in x or 'BAD ' in x for x in L), flush=True)
