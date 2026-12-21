#!/usr/bin/env python3
"""idxmerge.py NEW.pkl OLD.pkl OUT.pkl : back-fill rows that NEW lists as stale with OLD's census record (provisional, older sha)."""
import pickle, sys, collections
ent, rec, rev, stale = pickle.load(open(sys.argv[1], 'rb'))
o = pickle.load(open(sys.argv[2], 'rb')); orec = o[1]
prov = set()
for a in stale:
    if a in orec: rec[a] = dict(orec[a]); rec[a]['prov'] = True; prov.add(a)
rev = collections.defaultdict(list)
for a, r in rec.items():
    for sym, t in r['binds']: rev[t].append((a, sym))
pickle.dump((ent, rec, dict(rev), stale, prov), open(sys.argv[3], 'wb'))
print('stale', len(stale), 'back-filled (provisional)', len(prov), 'still missing', len(stale) - len(prov))
