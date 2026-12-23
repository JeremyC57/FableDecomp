#!/usr/bin/env python3
"""copies_head.py: for the rows of tmp/COMPARE_A.tsv with a copy that is not retail's (mine or A's): the same check on HEAD's own object. Writes tmp/COPIES.tsv: row, new in ours, new in A's, at HEAD already."""
import os, sys, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.argv = sys.argv[:1]; import compare_a as C
o = open(C.R + '/tmp/COPIES.tsv', 'w')
for l in open(C.R + '/tmp/COMPARE_A.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) < 10 or not (q[6] or q[7]): continue
    a = q[0]; t = open(glob.glob(C.W + '/rebuild/src/compiled/%s/%s/*_%s.cpp' % (a[:2], a[2:4], a))[0], errors='replace', newline='').read().replace('\r\n', '\n'); g, b, lf = C.comp(a, t, None)
    h = set(C.bad(b, lf)); x, y = set(q[6].split()), set(q[7].split()); o.write('\t'.join((a, ' '.join(sorted(x - h)), ' '.join(sorted(y - h)), ' '.join(sorted(h)))) + '\n')
