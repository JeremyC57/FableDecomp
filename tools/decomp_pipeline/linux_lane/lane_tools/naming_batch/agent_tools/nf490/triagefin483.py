#!/usr/bin/env python3
"""triagefin483.py: merge work/triage_pass1.tsv (triage483.py) with work/triage_slots.tsv (slots483.py) into TRIAGE.tsv.
An (a) row keeps its letter only when the declaring header's vftable under the landed define block puts M at the pool's retail slot
(R482-2); a MISMATCH / NOT_IN_TABLE / NO_TABLE row becomes (d) with that reason. Writes work/triage_counts.tsv (per class, per letter)."""
import csv, os, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sl = {r['address']: r for r in csv.DictReader(open(A + '/work/triage_slots.tsv'), delimiter='\t')}
rows = list(csv.DictReader(open(A + '/work/triage_pass1.tsv'), delimiter='\t'))
cols = list(rows[0].keys()) + ['slot_check']
out = []
for r in rows:
    s = sl.get(r['address']); r['slot_check'] = ''
    if r['class_ab'] == 'a':
        if not s: r['slot_check'] = 'NOT_RUN'; r['class_ab'] = 'd'; r['reason'] = 'slot check not run (no define block); ' + r['reason']
        else:
            v = s['verdict'].split()[0]
            r['slot_check'] = '%s retail=%s base=%s (%s, %s)' % (v, s['retail_slot'], s['base_slot'], s['entry'], s['verdict'].split()[-1])
            if v != 'MATCH':
                r['class_ab'] = 'd'; r['reason'] = 'R482-2 slot check %s (retail slot %s, base-header slot %s): %s' % (v, s['retail_slot'], s['base_slot'] or '-', r['reason'])
    out.append(r)
with open(A + '/TRIAGE.tsv', 'w') as f:
    f.write('\t'.join(cols) + '\n')
    for r in out: f.write('\t'.join(r[c] for c in cols) + '\n')
c = collections.Counter(r['class_ab'] for r in out); print(dict(c))
print(collections.Counter((r['class_ab'], r['route']) for r in out))
pc = collections.Counter((r['class'], r['class_ab']) for r in out)
with open(A + '/work/triage_counts.tsv', 'w') as f:
    for (cl, k), n in sorted(pc.items(), key=lambda x: (-x[1], x[0])): f.write('%s\t%s\t%d\n' % (cl, k, n))
print('one-set rows:', sum(1 for r in out if r['pdb_sets'] == 'one'))
