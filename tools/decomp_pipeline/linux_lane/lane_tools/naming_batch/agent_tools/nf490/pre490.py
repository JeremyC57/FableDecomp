#!/usr/bin/env python3
"""pre490.py test|src <gen_dir> <addr...>: clang NOWCHAR prechecks through nf.py pre (absolute paths) -> work/pre.log.
test: the landed test of each row (before its lock); src: the HEAD source and <gen_dir>/<a>.cpp (after the lock; the lock is checked)."""
import sys, os, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); S = str(nf.S)
mode, gd, rows = sys.argv[1], sys.argv[2], sys.argv[3:]
for a in rows:
    if mode == 'test':
        t = nf.test_of(a)
        if t and t.exists(): subprocess.run(['python3', A + '/tools/nf.py', 'pre', 'test_' + a, str(t), 'nowchar'])
        else: open(A + '/work/pre.log', 'a').write('notest %s\n' % a)
    else:
        o = open(S + '/w22/nflocks/%s/owner' % a).read().strip() if os.path.exists(S + '/w22/nflocks/%s/owner' % a) else ''
        if o != 'NF490': open(A + '/work/pre.log', 'a').write('NOLOCK %s %s\n' % (a, o)); continue
        subprocess.run(['python3', A + '/tools/nf.py', 'pre', 'head_' + a, str(nf.src_of(a)), 'nowchar'])
        subprocess.run(['python3', A + '/tools/nf.py', 'pre', 'new_' + a, os.path.abspath(gd + '/%s.cpp' % a), 'nowchar'])
