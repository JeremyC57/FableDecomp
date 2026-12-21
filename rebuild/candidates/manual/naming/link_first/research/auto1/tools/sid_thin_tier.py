#!/usr/bin/env python3
"""sid_thin_tier.py : per-target class of the SID thin-home dry run (work/sid_thin.jsonl -> work/sid_thin_tier.tsv).
ok_AB (every copy line passes, tracker-moving name class) / ok_C (a third caller spelling stays: Q1) / ok_wrongdir / ok_O (old-self
binders) / fail. Compile level only: no build, no gate; strong DATA definitions of the binder unit are not checked here."""
import json, collections, pickle, csv
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/'
T = collections.defaultdict(list)
for l in open(S + 'work/sid_thin.jsonl'):
    r = json.loads(l); T[r['T']].append(r)
ix = pickle.load(open(S + 'work/idx_r40b.pkl', 'rb')); rec, rev = ix[1], ix[2]
B = json.load(open(S + 'work/base_r40.json'))
selfof = collections.defaultdict(set)
for a, r in rec.items():
    if r.get('self'): selfof[r['self']].add(a)
w = open(S + 'work/sid_thin_tier.tsv', 'w'); w.write('address\tclass\tbinders\n'); c = collections.Counter()
for t, l in sorted(T.items()):
    if not all(r['res'] == 'OK' for r in l): v = 'fail'
    else:
        X = l[0]['X']; selfs = rec.get(t, {}).get('self', '')
        third = set(x for _, x in rev.get(t, []) if x not in (X, selfs)); oldb = set(b for b, x in rev.get(t, []) if x == selfs and b != t)
        pdb = B.get(t, {}).get('pdb_spelling', '')
        v = 'ok_S' if X == selfs else 'ok_X2' if selfof.get(X, set()) - {t} else 'ok_O' if oldb else 'ok_wrongdir' if (pdb and pdb != X) else 'ok_C' if third else 'ok_AB'
    c[v] += 1; w.write('%s\t%s\t%s\n' % (t, v, ','.join(r['B'] for r in l)))
print(dict(c))
