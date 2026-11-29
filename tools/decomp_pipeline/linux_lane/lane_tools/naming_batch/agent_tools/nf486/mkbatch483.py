#!/usr/bin/env python3
"""mkbatch483.py <batch> <gen_batch> <addr...>: a gate batch from generated rows: rows/<a>.cpp, orig/, evidence/layout_<a>.txt copied
from batches/<gen>/; rows.txt; selfren.tsv (address, pool landed_self, pool pdb_virtual, address); renames.tsv empty (callee renames are
added only after the observed UND delta is checked against the tracker's pdb_spelling of each xrcheck target)."""
import sys, os, shutil
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
b, g = sys.argv[1:3]; rows = sys.argv[3:]; B = A + '/batches/' + b; G = A + '/batches/' + g
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
for d in ('rows', 'orig/rows', 'orig/tests', 'evidence', 'tests'): os.makedirs(B + '/' + d, exist_ok=True)
for a in rows:
    shutil.copy(G + '/rows/%s.cpp' % a, B + '/rows/')
    shutil.copy(G + '/orig/rows/%s.cpp' % a, B + '/orig/rows/')
    if os.path.exists(G + '/orig/tests/%s_test.cpp' % a): shutil.copy(G + '/orig/tests/%s_test.cpp' % a, B + '/orig/tests/')
    shutil.copy(G + '/evidence/layout_%s.txt' % a, B + '/evidence/')
open(B + '/rows.txt', 'w').write('\n'.join(rows) + '\n')
open(B + '/selfren.tsv', 'w').write(''.join('%s\t%s\t%s\t%s\n' % (a, pool[a][1], pool[a][2], a) for a in rows if a in pool))
if not os.path.exists(B + '/renames.tsv'): open(B + '/renames.tsv', 'w').write('')
print(b, len(rows))
