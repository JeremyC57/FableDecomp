#!/usr/bin/env python3
"""mkbatch484.py <batch> <addr>:<gen_batch> ...: mkbatch483.py over rows from several generator batches (rows/, orig/, evidence/layout_<a>.txt
copied; rows.txt; selfren.tsv from the pool; empty renames.tsv) and batches/<b>/CATEGORY.tsv (address, gen batch, generator verdict detail)."""
import sys, os, shutil
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
b = sys.argv[1]; pairs = [x.split(':') for x in sys.argv[2:]]; B = A + '/batches/' + b
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
for d in ('rows', 'orig/rows', 'orig/tests', 'evidence', 'tests'): os.makedirs(B + '/' + d, exist_ok=True)
cat = []
for a, g in pairs:
    G = A + '/batches/' + g
    shutil.copy(G + '/rows/%s.cpp' % a, B + '/rows/'); shutil.copy(G + '/orig/rows/%s.cpp' % a, B + '/orig/rows/')
    if os.path.exists(G + '/orig/tests/%s_test.cpp' % a): shutil.copy(G + '/orig/tests/%s_test.cpp' % a, B + '/orig/tests/')
    shutil.copy(G + '/evidence/layout_%s.txt' % a, B + '/evidence/')
    det = [l.rstrip('\n').split('\t') for l in open(A + '/work/port_%s.tsv' % g) if l.split('\t')[0] == a][-1]
    cat.append('%s\t%s\t%s\t%s' % (a, g, det[1], det[2]))
rows = [a for a, g in pairs]
open(B + '/rows.txt', 'w').write('\n'.join(rows) + '\n')
open(B + '/selfren.tsv', 'w').write(''.join('%s\t%s\t%s\t%s\n' % (a, pool[a][1], pool[a][2], a) for a in rows))
if not os.path.exists(B + '/renames.tsv'): open(B + '/renames.tsv', 'w').write('')
open(B + '/CATEGORY.tsv', 'w').write('address\tgen\tverdict\tdetail\n' + '\n'.join(cat) + '\n')
print(b, len(rows))
