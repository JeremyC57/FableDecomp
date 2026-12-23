#!/usr/bin/env python3
"""homecmp.py TRYDIR ADDR... : every pick-any copy in the trial objects TRYDIR/ADDR/ADDR.obj whose name is the self of a landed row outside the list: compile that row at HEAD
(tryw.sh, one at a time) and compare (comdat_cmp). Prints home, symbol, copy selection in the home, result, emitters."""
import sys, os, subprocess, glob, collections
D, A = sys.argv[1], sys.argv[2:]; W = os.environ['W']; B = '/opt/fable_lane/p9_b6'; CK = W + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
sy = lambda o: [l.split(None, 1) for l in subprocess.run(['python3', B + '/tools/syms.py', o], capture_output=True, text=True).stdout.splitlines()]
self_ = {}
for l in open(W + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t'); self_[q[1]] = q[0]
need = collections.defaultdict(list)
for a in A:
    for k, n in sy('%s/%s/%s.obj' % (D, a, a)):
        n = n.split()[0]
        if k == 'P' and n in self_ and self_[n] not in A: need[(self_[n], n)].append(a)
for (h, n), em in sorted(need.items()):
    o = '%s/w2/try/%s/%s.obj' % (B, h, h)
    if not os.path.exists(o) or os.environ.get('FRESH'):
        p = glob.glob('%s/rebuild/src/compiled/00/*/*_%s.cpp' % (W, h))
        if len(p) != 1: print(h, 'NO SOURCE', n[:90]); continue
        subprocess.run(['bash', B + '/tools/tryw.sh', p[0], h], capture_output=True)
    if not os.path.exists(o): print(h, 'NOT COMPILED', n[:90], flush=True); continue
    hk = [k for k, x in sy(o) if x.split()[0] == n]
    c = (subprocess.run(['python3', CK, n, em[0] and '%s/%s/%s.obj' % (D, em[0], em[0]), o], capture_output=True, text=True).stdout.strip().splitlines() or ['?'])[-1]
    print(h, hk[0] if hk else '-', c[:60], n[:100], ','.join(em), flush=True)
