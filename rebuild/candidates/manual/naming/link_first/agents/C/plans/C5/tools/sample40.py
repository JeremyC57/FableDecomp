#!/usr/bin/env python3
"""sample40.py [n seed]: real compiles of n random landed includers (rows) of the changed headers, switches off: HEAD headers against blocks/ in front. Compared: grade and every COMDAT section's
bytes, symbol names and relocations (objdump), so any difference in emitted code or tables shows. --fault: one member more in an overlay copy of a header must be noticed."""
import contextlib, io, os, random, re, shutil, subprocess, sys, hashlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv[1:]; sys.argv = sys.argv[:1]; import cc
R = os.environ['S'] + '/research/C5'; W = os.environ['FABLE_ROOT']; fault = '--fault' in A; A = [x for x in A if x[0] != '-']
u = [l.split('\t') for l in open(R + '/tmp/INCLUDERS.tsv')]; f = [x for y in u for x in y if x.endswith('.cpp') and '/compiled/' in x and not x.endswith('_test.cpp')]
random.seed(int(A[1]) if len(A) > 1 else 20261223); s = random.sample(sorted(set(f)), int(A[0]) if A else 40)
def norm(a):
    b = R + '/tmp/obj/%s/%s.obj' % (a, a)
    if not os.path.exists(b): return None
    t = subprocess.run(['objdump', '-s', '-r', '-t', b], capture_output=True, text=True).stdout; t = '\n'.join(x for x in t.split('\n') if 'file format' not in x)
    return hashlib.sha1(re.sub(r'(?s)Contents of section \.debug.*?(?=Contents|\Z)', '', t).encode()).hexdigest()
def go(p, h):
    a = re.search(r'_([0-9a-f]{8})\.cpp$', p)[1]; q = R + '/tmp/try/%s.cpp' % a; shutil.copy(W + '/' + p if not p.startswith('/') else p, q); os.environ.pop('FABLE_HDR_OVERLAY', None); h and os.environ.__setitem__('FABLE_HDR_OVERLAY', h); o = R + '/tmp/obj/%s/%s.obj' % (a, a)
    if os.path.exists(o): os.remove(o)
    with contextlib.redirect_stdout(io.StringIO()): r = cc.one(q)
    return a, r[1], norm(a)
if __name__ == '__main__':
    n = 0
    for p in s:
        a, g0, h0 = go(p, None); _, g1, h1 = go(p, R + ('/tmp/faulthdr' if fault else '/blocks')); same = g0 == g1 and h0 and h0 == h1; n += bool(same); print(a, g0, g1, 'object equal' if same else 'DIFFERENT', flush=True)
    print('equal', n, 'of', len(s))
