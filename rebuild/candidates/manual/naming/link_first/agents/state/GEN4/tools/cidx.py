#!/usr/bin/env python3
"""cidx.py OUT.pkl : GEN4 current census index at the worktree HEAD (FZ2 idx.py logic): catalog entries, per row grade/self/binds
(only census entries at the row's current source sha), reverse binder index. Rows without a current census entry are listed as stale."""
import re, os, sys, hashlib, collections, pickle
S = os.environ['S']; ROOT = os.environ.get('W', S + '/wt_gen1')
ps = open(ROOT + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower().replace('0x', '')] = kv
rec = {}; stale = []
for a, kv in ent.items():
    try: b = open(ROOT + '/rebuild/src/compiled/' + kv['Source'], 'rb').read()
    except OSError: continue
    f = '%s/census/cache/%s.%s.tsv' % (S, a, hashlib.sha1(b).hexdigest())
    if not os.path.exists(f): stale.append(a); continue
    L = open(f, encoding='utf-8', errors='replace').read().split('\n'); h = L[0].split('\t')
    rec[a] = dict(grade=h[1], self=h[4] if len(h) > 4 else '', binds=[tuple(x.split('\t')[:2]) for x in L[1:] if '\t' in x], src=kv['Source'])
rev = collections.defaultdict(list)
for a, r in rec.items():
    for sym, t in r['binds']: rev[t].append((a, sym))
pickle.dump((ent, rec, dict(rev), stale), open(sys.argv[1], 'wb'))
print('catalog', len(ent), 'census rows', len(rec), 'stale', len(stale))
