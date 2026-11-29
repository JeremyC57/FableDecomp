#!/usr/bin/env python3
"""pool486.py: recompute the self-flip pool's open rows against rebuild/oracles/self_symbols.tsv -> work/pool_open.tsv
(address state self_now lock nf487 route class_ab). state flipped = self_symbols holds the pool pdb_virtual; open otherwise."""
import os, glob, csv
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
S = os.path.dirname(os.path.dirname(A))
R = '/home/user/FableDecomp'
ss = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t'); ss[f[0].lower()] = f[1] if len(f) > 1 else ''
tri = {r['address']: r for r in csv.DictReader(open(A + '/input/TRIAGE.tsv'), delimiter='\t')}
n487 = set()
for f in glob.glob(S + '/w22/agentNF489/batches/*/rows/*.cpp'):
    n487.add(os.path.basename(f).split('.')[0].split('_')[0].lower())
out = ['address\tstate\tself_now\tlock\tnf487\troute\tclass_ab']
c = {}
for r in csv.DictReader(open(A + '/input/SELF_FLIP_POOL.tsv'), delimiter='\t'):
    a = r['address'].lower(); now = ss.get(a, '')
    st = 'flipped' if now == r['pdb_virtual'] else 'open'
    p = S + '/w22/nflocks/%s/owner' % a
    lk = open(p).read().strip() if os.path.exists(p) else ''
    if lk == 'released': lk = ''
    t = tri.get(a, {})
    out.append('\t'.join([a, st, now, lk, 'NF487' if a in n487 else '', t.get('route', ''), t.get('class_ab', '')]))
    c[st] = c.get(st, 0) + 1
open(A + '/work/pool_open.tsv', 'w').write('\n'.join(out) + '\n')
print(c, 'nf487 rows', len(n487))
