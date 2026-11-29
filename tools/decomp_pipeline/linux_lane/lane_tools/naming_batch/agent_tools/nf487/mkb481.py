#!/usr/bin/env python3
"""mkb481.py <gen dir> <batch> <row...>: make batches/<batch>/ for land_scripted-style hand-back from gen481.py output:
rows/<a>.cpp (generated), orig/rows/<a>.cpp + orig/tests/<a>_test.cpp (repo copies by catalog address), rows.txt, renames.tsv
(address, old, new, target: one line per rebind of PLAN.tsv), testhits.tsv (rows whose landed test names an old identifier: those need
the q2 stub rename before they can be gated). Does NOT claim locks (pre481.sh the HEAD row + test first, then lock.sh)."""
import sys, os, re, csv, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); g, b = sys.argv[1], sys.argv[2]; rows = sys.argv[3:]
B = W + '/batches/' + b
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence'): os.makedirs(B + '/' + d, exist_ok=True)
plan = [r for r in list(csv.reader(open(g + '/PLAN.tsv'), delimiter='\t'))[1:] if r[0] in rows]
ren = []; th = []
for a in rows:
    shutil.copy(g + '/rows/%s.cpp' % a, B + '/rows/%s.cpp' % a)
    shutil.copy(str(nf.src_of(a)), B + '/orig/rows/%s.cpp' % a)
    t = nf.test_of(a)
    if t and t.exists():
        shutil.copy(str(t), B + '/orig/tests/%s_test.cpp' % a)
        tt = t.read_text(encoding='utf-8', errors='replace')
        for r in plan:
            if r[0] != a: continue
            m = re.match(r'[?@_]+([A-Za-z_]\w*?)(?:@|$)', r[2])
            if m and re.search(r'(?<!\w)%s(?!\w)' % re.escape(m.group(1)), tt): th.append((a, r[2], m.group(1)))
for r in plan: ren.append((r[0], r[2], r[3], r[4]))
open(B + '/rows.txt', 'w').write(''.join(a + '\n' for a in rows))
open(B + '/renames.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in ren))
open(B + '/testhits.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in th))
print(b, 'rows', len(rows), 'renames', len(ren), 'test hits', len(th))
