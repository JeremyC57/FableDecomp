#!/usr/bin/env python3
"""plan7_queues.py WORK_DIR NAMING_DIR : the two PLAN7 Claude queues, ordered by class density.

Input: WORK_DIR/open.pkl as written by plan6/tools/plan6_classify.py (one dict per open record: address, lane, family, unit, status,
route, shape, tier, cand, nrows, cls, hashdr, tmpl, t3, tgtsrc). Output: NAMING_DIR/plan7/queue/Q1.tsv (PLAN5 lane A) and Q2.tsv
(lanes C and B), plus PILOTS.tsv (the three 40-record pilot samples). No file holds a name; targets stay in the tracker and the map.

Order inside a queue (PLAN7 section 2): one dense class unit, then that producer's pilot(s), then the rest of the dense class units
(3 or more records with a proven or candidate target, largest first), data units (route L with a target, by family), batches of the
sparse targeted records (by route and family, 20 a batch), and last the records with no target outside the closed and pilot families.
est_moves = records x the PLAN7 rate of the unit kind (an estimate for sizing, not a target).
"""
import collections, os, pickle, sys

W, N = sys.argv[1], sys.argv[2]
recs = pickle.load(open(os.path.join(W, 'open.pkl'), 'rb'))
TGT = {'P1', 'P2', 'P3', 'LI', 'CA'}
CLOSED = {'D4', 'D5b', 'D7'}                       # owner 2026-12-18: finished as documented stand-ins
RATE = dict(dense=0.45, data=0.4, batch=0.15, notarget=0.1)
PROD = {'Q1': ('a',), 'Q2': ('c', 'b')}

def pick(rs, n, key):
    return [r['address'] for r in sorted(rs, key=key)[:n]]

# pilots: 40 records each (owner rules: T2 and D6 continue at 10 / 20 or more moves; G closes under 10)
by_route = collections.defaultdict(list)
for r in recs: by_route[r['route']].append(r)
csize = collections.Counter(r['cls'] for r in recs)
g = [r for r in by_route['G'] if r['family'] not in CLOSED and r['tier'] in TGT and r['lane'] == 'a']
t2 = [r for r in by_route['T'] if r['tier'] not in TGT and r['family'] not in CLOSED and r['lane'] in ('b', 'c')]
d6 = [r for r in by_route['S'] if r['lane'] == 'parked']
pil = {'PILOT-G': pick(g, 40, lambda r: (-csize[r['cls']], r['address'])),
       'PILOT-T2': pick(t2, 40, lambda r: (r['family'] != 'C6', -csize[r['cls']], r['address'])),
       'PILOT-D6': pick(d6, 40, lambda r: (r['tier'] not in TGT, -csize[r['cls']], r['address']))}
pset = {a for v in pil.values() for a in v}

os.makedirs(os.path.join(N, 'plan7/queue'), exist_ok=True)
with open(os.path.join(N, 'plan7/queue/PILOTS.tsv'), 'w') as f:
    f.write('pilot\tproducer\tthreshold\taddresses\n')
    f.write('PILOT-G\tQ1\t10 moves from 40, else one T3 family line\t%s\n' % ' '.join(pil['PILOT-G']))
    f.write('PILOT-T2\tQ2\t10 moves from 40, else documented stand-ins\t%s\n' % ' '.join(pil['PILOT-T2']))
    f.write('PILOT-D6\tQ2\t20 moves from 40, else documented stand-ins\t%s\n' % ' '.join(pil['PILOT-D6']))

summary = []
for q, lanes in PROD.items():
    mine = [r for r in recs if r['lane'] in lanes and r['address'] not in pset and r['route'] not in ('S', 'X') and r['family'] not in CLOSED]
    tg = [r for r in mine if r['tier'] in TGT and r['route'] != 'D']
    nt = [r for r in mine if not (r['tier'] in TGT and r['route'] != 'D') and r['route'] not in ('T', 'G')]   # templates / ??_G without a target: pilots decide
    cls = collections.defaultdict(list)
    for r in tg:
        if r['cls'] and r['route'] != 'L': cls[r['cls']].append(r)
    dense = sorted(((c, rs) for c, rs in cls.items() if len(rs) >= 3), key=lambda x: (-len(x[1]), x[0]))
    dset = {r['address'] for _, rs in dense for r in rs}
    data = collections.defaultdict(list); sparse = collections.defaultdict(list)
    for r in tg:
        if r['address'] in dset: continue
        (data if r['route'] == 'L' else sparse)[(r['route'], r['family'])].append(r)
    nta = collections.defaultdict(list)
    for r in nt: nta[(r['route'], r['cls'] or r['family'])].append(r)
    lines = []
    def add(unit, kind, rs, note=''):
        routes = collections.Counter(r['route'] for r in rs)
        lines.append((unit, ','.join('%s%d' % kv for kv in routes.most_common()), ' '.join(sorted(r['address'] for r in rs)),
                      round(len(rs) * RATE[kind]), note))
    if dense: c, rs = dense.pop(0); add('class:%s' % c, 'dense', rs, 'dense class unit: hport first pass, then hand ports in one kit')
    if q == 'Q1':
        lines.append(('pilot:PILOT-G', 'G40', 'see plan7/queue/PILOTS.tsv', 10, 'constructor-port route for ??_G / ??_E; under 10 moves: one T3 family line'))
    else:
        lines.append(('pilot:PILOT-T2', 'T40', 'see plan7/queue/PILOTS.tsv', 10, 'STLport spelling (R7d / R7e); under 10 moves: documented stand-ins'))
    for c, rs in dense: add('class:%s' % c, 'dense', rs, 'dense class unit: hport first pass, then hand ports in one kit')
    if q == 'Q2':
        lines.insert(3, ('pilot:PILOT-D6', 'S40', 'see plan7/queue/PILOTS.tsv', 20, 'shared stand-in names; owner: continue at 20 or more moves'))
    for (rt, fam), rs in sorted(data.items(), key=lambda x: -len(x[1])):
        for i in range(0, len(rs), 30): add('data:%s:%s:%03d' % (q, fam, i // 30 + 1), 'data', rs[i:i + 30], 'data / vftable names with a target (P4B_EP recipe, respell_batch --headers)')
    for (rt, fam), rs in sorted(sparse.items(), key=lambda x: -len(x[1])):
        rs = sorted(rs, key=lambda r: (r['cls'], r['address']))
        for i in range(0, len(rs), 20): add('batch:%s:%s:%s:%03d' % (q, rt, fam, i // 20 + 1), 'batch', rs[i:i + 20], 'sparse targeted records: hport first pass; hand only where a header port is one edit')
    for (rt, c), rs in sorted(nta.items(), key=lambda x: -len(x[1])):
        for i in range(0, len(rs), 30): add('bestguess:%s:%s:%s:%03d' % (q, rt, c, i // 30 + 1), 'notarget', rs[i:i + 30], 'no target in any source: best-guess name with a descriptive_names.tsv basis line, never over a proven name')
    with open(os.path.join(N, 'plan7/queue/%s.tsv' % q), 'w') as f:
        f.write('order\tunit\troutes\taddresses\test_moves\tnotes\n')
        for i, l in enumerate(lines, 1): f.write('%d\t%s\t%s\t%s\t%s\t%s\n' % ((i,) + l))
    summary.append('%s lanes %s: %d lines; dense %d records in %d classes, data %d, sparse %d, no target %d; est %d moves' % (
        q, '+'.join(lanes), len(lines), len(dset), len(dense) + 1 if dset else 0, sum(map(len, data.values())), sum(map(len, sparse.values())),
        len(nt), sum(l[3] for l in lines)))
print('\n'.join(summary))
