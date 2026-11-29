#!/usr/bin/env python3
"""mkbatch490.py <batch> <gen_dir> <selfren.tsv> <route> <addr...>: gate batch from generated sources <gen_dir>/<a>.cpp (NF490: access_fix490
--dry rows, or bcheck rows) keyed on a selfren file (address old new address) instead of the pool. rows/, orig/rows + orig/tests (HEAD),
rows.txt, selfren.tsv, empty renames.tsv, CATEGORY.tsv (route, the leaf note)."""
import sys, os, shutil, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
b, gd, sr, route, rows = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5:]; B = A + '/batches/' + b
ren = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(sr) if l.strip()}
for d in ('rows', 'orig/rows', 'orig/tests', 'evidence', 'tests'): os.makedirs(B + '/' + d, exist_ok=True)
cat = []; srcs = {}
for a in rows:
    s = str(nf.src_of(a)); assert s not in srcs, ('two rows share a source', a, srcs.get(s)); srcs[s] = a
    t = open(gd + '/%s.cpp' % a, encoding='utf-8').read(); old, new = ren[a][1], ren[a][2]
    lf = re.search(r'^// Leaf:\s*(\S+)', t, re.M)
    note = 'leaf=' + (lf.group(1) if lf else '-')
    assert not (lf and lf.group(1) == old), ('leaf still the old self', a)
    open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(t)
    shutil.copy(s, B + '/orig/rows/%s.cpp' % a)
    ts = nf.test_of(a)
    if ts and ts.exists(): shutil.copy(str(ts), B + '/orig/tests/%s_test.cpp' % a)
    cat.append('%s\t%s\t%s\t%s' % (a, os.path.basename(gd.rstrip('/')), route, note))
open(B + '/rows.txt', 'w').write('\n'.join(rows) + '\n')
open(B + '/selfren.tsv', 'w').write(''.join('%s\t%s\t%s\t%s\n' % (a, ren[a][1], ren[a][2], a) for a in rows))
if not os.path.exists(B + '/renames.tsv'): open(B + '/renames.tsv', 'w').write('')
open(B + '/CATEGORY.tsv', 'w').write('address\tgen\troute\tdetail\n' + '\n'.join(cat) + '\n')
print(b, len(rows))
