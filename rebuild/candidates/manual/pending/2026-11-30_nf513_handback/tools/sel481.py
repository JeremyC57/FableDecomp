#!/usr/bin/env python3
"""sel481.py <gen dir> [route...]: candidate rows for a new batch from a gen481 PLAN. Drops rows already in any batches/*/rows.txt,
rows or targets in a pending RESERVED.tsv (R480-1 / pass 25-31), rows locked by another owner ($S/w22/nflocks), and rows binding a
target any existing batch binds (no target shared between batches); then drops rows that share a target with a dropped row of the
same plan (so a target's callers move together). Prints `row<TAB>targets<TAB>modes`. Read-only."""
import sys, os, csv, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp/'; S = os.environ['S']
g = sys.argv[1]; routes = set(sys.argv[2:])
plan = list(csv.reader(open(g + '/PLAN.tsv'), delimiter='\t'))[1:]
if routes: plan = [p for p in plan if p[1] in routes]
inb = set(); btg = set()
for f in glob.glob(A + '/batches/*/rows.txt'): inb |= set(open(f).read().split())
for f in glob.glob(A + '/batches/*/renames.tsv'):
    for l in csv.reader(open(f), delimiter='\t'): btg.add(l[3])
res = set()
for f in glob.glob(R + 'rebuild/candidates/manual/pending/*/RESERVED.tsv'):
    for l in list(csv.reader(open(f), delimiter='\t'))[1:]:
        if l: res.add(l[0].lower().replace('0x', ''))
def other_lock(a):
    try: o = open('%s/w22/nflocks/%s/owner' % (S, a)).read().strip()
    except OSError: return False
    return o not in ('released', 'NF513')
by = collections.defaultdict(list)
for p in plan: by[p[0]].append(p)
drop = {}
for a, ps in by.items():
    why = 'in a batch' if a in inb else 'reserved row' if a in res else 'locked' if other_lock(a) else \
          'reserved target' if any(p[4] in res for p in ps) else 'target in a batch' if any(p[4] in btg for p in ps) else ''
    if why: drop[a] = why
while True:
    bad = {p[4] for a in drop for p in by[a]}
    more = [a for a, ps in by.items() if a not in drop and any(p[4] in bad for p in ps)]
    if not more: break
    for a in more: drop[a] = 'shares a target with a dropped row'
sys.stderr.write('%s\n' % dict(collections.Counter(drop.values())))
for a in sorted(by):
    if a not in drop: print('%s\t%s\t%s' % (a, ','.join(sorted({p[4] for p in by[a]})), ','.join(sorted({p[1] for p in by[a]}))))
