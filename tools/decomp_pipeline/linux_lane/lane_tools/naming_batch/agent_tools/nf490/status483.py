#!/usr/bin/env python3
"""status483.py <ready batch...>: STATUS.tsv for every entry NF483 touched.
  Part A (the 15 CTCInventoryBase remainder lines of input/STATUS.tsv that were not-reached): per-row hold reasons (REASON_A);
  Part B (input/SELF_FLIP_POOL.tsv, 506 rows): `done` when the row is ACCEPT in a ready batch's RESULTS.tsv, else from TRIAGE.tsv
  (a not generated / failed generation / held gate, b / c / d with the triage reason).
Columns: part, address, target_or_self, status, note."""
import sys, os, csv, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
acc = {}; held = {}
for b in sys.argv[1:]:
    p = A + '/batches/%s/RESULTS.tsv' % b
    if not os.path.exists(p): continue
    for r in csv.DictReader(open(p), delimiter='\t'):
        a = r.get('address', '').lower().replace('0x', '')
        (acc if r.get('verdict', '').startswith('ACCEPT') else held)[a] = (b, r.get('reason', ''))
gen = {}
for f in sorted(os.listdir(A + '/work')):
    if f.startswith('port_') and f.endswith('.tsv'):
        for l in open(A + '/work/' + f):
            x = l.rstrip('\n').split('\t')
            if len(x) >= 2: gen[x[0]] = (f[5:-4], x[1], x[2] if len(x) > 2 else '')
REASON_A = {}
if os.path.exists(A + '/work/partA_reasons.tsv'):
    for l in open(A + '/work/partA_reasons.tsv'):
        x = l.rstrip('\n').split('\t'); REASON_A[x[0]] = (x[1], x[2])
out = []
st = list(csv.DictReader(open(A + '/input/STATUS.tsv'), delimiter='\t'))
for r in st:
    if 'CTCInventoryBase' in r['caller_spelling'] and r['status'] == 'not-reached':
        s, n = REASON_A.get(r['caller'], ('not-reached', 'not reached by NF483'))
        out.append(('A', r['caller'], r['target'], s, n))
RES = set(open(A + '/work/reserved.txt').read().split()) if os.path.exists(A + '/work/reserved.txt') else set()
T3 = open('/home/user/FableDecomp/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8', errors='replace').read().lower()
for r in csv.DictReader(open(A + '/TRIAGE.tsv'), delimiter='\t'):
    a = r['address']
    if a not in acc and a in RES: out.append(('B', a, a, 'skipped-held', 'stay-off: standing held row / Codex RESERVED (work/reserved.txt); triage (%s) %s' % (r['class_ab'], r['route']))); continue
    if a not in acc and a not in held and a in T3: out.append(('B', a, a, 'skipped-held', 'stay-off: named in T3_PORT_QUEUE.tsv; triage (%s) %s' % (r['class_ab'], r['route']))); continue
    if a in acc: out.append(('B', a, a, 'done', 'batch %s (route %s, class port onto %s; self QAE -> UAE)' % (acc[a][0], r['route'], r['declaring'].split('|')[0])))
    elif a in held: out.append(('B', a, a, 'skipped-held', 'batch %s gate hold: %s' % held[a]))
    elif r['class_ab'] == 'a':
        g = gen.get(a)
        if g and g[1] != 'LAYOUT_OK': out.append(('B', a, a, 'skipped-port', 'triage (a) %s; generator %s %s: %s' % (r['route'], g[0], g[1], g[2][:200])))
        elif r['route'] in ('B-nobase', 'A-own-header'): out.append(('B', a, a, 'skipped-held', 'triage (a) route %s: needs ruling %s' % (r['route'], 'R483-1' if r['route'] == 'B-nobase' else 'R483-2')))
        else: out.append(('B', a, a, 'not-reached', 'triage (a) route %s (%s), not generated this round' % (r['route'], r['declaring'].split('|')[0])))
    else:
        out.append(('B', a, a, {'b': 'skipped-port', 'c': 'skipped-port', 'd': 'skipped-held'}[r['class_ab']], 'triage (%s): %s' % (r['class_ab'], r['reason'][:300])))
with open(A + '/STATUS.tsv', 'w') as f:
    f.write('part\taddress\ttarget_or_self\tstatus\tnote\n')
    for o in out: f.write('\t'.join(o) + '\n')
print(collections.Counter((o[0], o[3]) for o in out))
