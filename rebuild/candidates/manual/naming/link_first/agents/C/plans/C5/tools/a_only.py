#!/usr/bin/env python3
"""a_only.py: rows that A lists as proven and my run did not close (tmp/batch.tsv `no`): A's text compiled once to read which tables of the list it closes and which copies differ. Then the copies of my own
rows that A does not have. Writes tmp/A_ONLY.tsv and tmp/COPIES_OURS.tsv (row, new copies that are not retail's, those at HEAD already)."""
import glob, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.argv = sys.argv[:1]; import compare_a as C
B = {l.split('\t')[0]: l.rstrip('\n').split('\t')[5] for l in open(C.R + '/tmp/batch.tsv')}; o = open(C.R + '/tmp/A_ONLY.tsv', 'w'); p = open(C.R + '/tmp/COPIES_OURS.tsv', 'w')
for a in B:
    pa = a in C.A and C.A[a]['verdict'].startswith('proven')
    hf = glob.glob(C.W + '/rebuild/src/compiled/%s/%s/*_%s.cpp' % (a[:2], a[2:4], a)); hd = lambda f: open(f, errors='replace', newline='').read().replace('\r\n', '\n')
    if pa and B[a] == 'no':
        f = glob.glob(C.R + '/tmp/A/rebuild/src/compiled/*/*/*_%s.cpp' % a)
        if not f: o.write(a + '\tno text\t\t\t\n'); continue
        g, b, l = C.comp(a, hd(f[0]), None); t = C.grade.tables(b) if b else {}; o.write('\t'.join((a, g, ' ; '.join('%s %s' % (n, (C.grade.check(n, t[n])[0] or '?')) for n in sorted(t)), C.A[a]['copies'], C.A[a]['respell'][:300])) + '\n'); o.flush()
    elif not pa and B[a] != 'no':
        g, b, l = C.comp(a, hd(C.R + '/tmp/done/%s.cpp' % a), C.R + '/blocks'); x = set(C.bad(b, l))
        h = set(C.bad(C.comp(a, hd(hf[0]), None)[1], l)) if x else set(); p.write('\t'.join((a, g, ' '.join(sorted(x - h)), ' '.join(sorted(x & h)))) + '\n'); p.flush()
