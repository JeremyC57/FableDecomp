#!/usr/bin/env python3
"""prune480.py <batch> <reason-tag> <addr...>: take rows out of a batch before grading (precheck failure etc.): their rows/, tests/,
orig/ files are removed with clean.py, rows.txt and renames.tsv are filtered, the lock is released through lock.sh, and a line per
row goes to work/pruned.tsv (batch, row, reason) so triage480.py reports them as residue."""
import sys, os, subprocess
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
NB = R + '/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/'
b, why = sys.argv[1:3]; out = set(sys.argv[3:]); B = A + '/batches/' + b
for a in sorted(out):
    for x in ('rows/%s.cpp', 'tests/%s_test.cpp', 'orig/rows/%s.cpp', 'orig/tests/%s_test.cpp'):
        if os.path.exists(B + '/' + x % a): subprocess.run(['python3', NB + 'clean.py', A, B + '/' + x % a], capture_output=True)
    subprocess.run(['bash', NB + 'lock.sh', 'NF483', a, 'release'], capture_output=True, env=dict(os.environ))
    e = open(A + '/work/pre_err_%sN_%s.txt' % (b, a)).readline().strip().split('error: ')[-1][:150] if os.path.exists(A + '/work/pre_err_%sN_%s.txt' % (b, a)) else ''
    open(A + '/work/pruned.tsv', 'a').write('%s\t%s\t%s%s\n' % (b, a, why, (': ' + e) if e else ''))
for n in ('rows.txt', 'renames.tsv'):
    L = open(B + '/' + n).read().splitlines(); open(B + '/' + n, 'w').write(''.join(l + '\n' for l in L if l.split('\t')[0] not in out))
print('pruned', len(out))
