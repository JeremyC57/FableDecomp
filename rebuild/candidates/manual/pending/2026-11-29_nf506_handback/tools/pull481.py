#!/usr/bin/env python3
"""pull481.py <batch> <reason> <row...>: take rows out of an UNGATED batch (before its chain runs): rows.txt, renames.tsv, testhits.tsv,
rows/, orig/rows, orig/tests, tests/ (files removed with clean.py), work/refscan_<b>_syms.txt rebuilt, locks released, one line each
appended to batches/PULLED.tsv (batch, row, reason)."""
import sys, os, csv, subprocess, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b, why = sys.argv[1], sys.argv[2]; rows = set(sys.argv[3:]); B = A + '/batches/' + b
CLEAN = '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py'
LOCK = '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh'
for f in ('rows.txt', 'renames.tsv', 'testhits.tsv'):
    if os.path.exists(B + '/' + f):
        L = open(B + '/' + f).read().splitlines(True)
        open(B + '/' + f, 'w').write(''.join(l for l in L if l.split('\t')[0].strip() not in rows))
fs = [B + '/' + d % a for a in rows for d in ('rows/%s.cpp', 'orig/rows/%s.cpp', 'orig/tests/%s_test.cpp', 'tests/%s_test.cpp') if os.path.exists(B + '/' + d % a)]
if fs: subprocess.run(['python3', CLEAN, A] + fs, check=True, stdout=subprocess.DEVNULL)
d = collections.defaultdict(set)
for r in csv.reader(open(B + '/renames.tsv'), delimiter='\t'):
    if r: d[r[1]].add(r[0])
open(A + '/work/refscan_%s_syms.txt' % b, 'w').write(''.join('%s\t%s\n' % (s, ','.join(sorted(v))) for s, v in sorted(d.items())))
for a in sorted(rows):
    print(subprocess.run(['bash', LOCK, 'NF506', a, 'release'], capture_output=True, text=True).stdout.strip())
open(A + '/batches/PULLED.tsv', 'a').write(''.join('%s\t%s\t%s\n' % (b, a, why) for a in sorted(rows)))
