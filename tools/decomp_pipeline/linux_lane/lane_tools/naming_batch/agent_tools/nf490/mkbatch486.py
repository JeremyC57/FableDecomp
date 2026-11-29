#!/usr/bin/env python3
"""mkbatch486.py <batch> <gen_dir> <addr...>: gate batch from generated sources <gen_dir>/<a>.cpp (step 1: work/bcheck, the R484-1 `virtual`
form). rows/ (the generated source with a full mangled `// Leaf:` equal to the pool landed_self rewritten to the pool pdb_virtual), orig/rows +
orig/tests (HEAD), rows.txt, selfren.tsv from the pool, empty renames.tsv, CATEGORY.tsv."""
import sys, os, shutil, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
b, gd, rows = sys.argv[1], sys.argv[2], sys.argv[3:]; B = A + '/batches/' + b
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
for d in ('rows', 'orig/rows', 'orig/tests', 'evidence', 'tests'): os.makedirs(B + '/' + d, exist_ok=True)
cat = []
for a in rows:
    t = open(gd + '/%s.cpp' % a, encoding='utf-8').read(); old, new = pool[a][1], pool[a][2]
    lf = re.search(r'^// Leaf:\s*(\S+)', t, re.M); note = 'leaf-bare'
    if lf and lf.group(1) == old:
        t = t[:lf.start(1)] + new + t[lf.end(1):]; note = 'leaf-rewritten'
    elif lf and lf.group(1).startswith('?'): note = 'leaf-other:' + lf.group(1)
    open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(t)
    shutil.copy(str(nf.src_of(a)), B + '/orig/rows/%s.cpp' % a)
    ts = nf.test_of(a)
    if ts and ts.exists(): shutil.copy(str(ts), B + '/orig/tests/%s_test.cpp' % a)
    cat.append('%s\t%s\tR484-1\t%s' % (a, os.path.basename(gd), note))
open(B + '/rows.txt', 'w').write('\n'.join(rows) + '\n')
open(B + '/selfren.tsv', 'w').write(''.join('%s\t%s\t%s\t%s\n' % (a, pool[a][1], pool[a][2], a) for a in rows))
if not os.path.exists(B + '/renames.tsv'): open(B + '/renames.tsv', 'w').write('')
open(B + '/CATEGORY.tsv', 'w').write('address\tgen\tverdict\tdetail\n' + '\n'.join(cat) + '\n')
print(b, len(rows)); print('\n'.join(cat))
