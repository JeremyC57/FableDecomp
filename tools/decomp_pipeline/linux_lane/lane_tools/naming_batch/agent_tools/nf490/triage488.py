#!/usr/bin/env python3
"""triage488.py: TRIAGE.tsv carried forward = input/TRIAGE.tsv (NF486, 216 rows; pool486.py reads `route` from it) with this round's
status / batch / step on every row NF488 touched (STATUS.tsv) and the 33 R486-1 (c) rows added (route `(c)`)."""
import os, csv
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/'
rows = list(csv.DictReader(open(A + 'input/TRIAGE.tsv'), delimiter='\t')); hdr = list(rows[0].keys())
st = {r['address']: r for r in csv.DictReader(open(A + 'STATUS.tsv'), delimiter='\t')}
seen = set()
for r in rows:
    a = r['address']; seen.add(a)
    if a in st:
        s = st[a]; r['status'] = s['status']; r['step'] = 'NF488 ' + s['reason'].split(':')[0][:80]
        r['batch'] = s['reason'].split(' ')[0] if s['status'] == 'done' else ''
for a, s in sorted(st.items()):
    if a in seen: continue
    rows.append({'address': a, 'class': s['class'], 'method': s['method'], 'route': s['route'], 'step': 'NF488 R486-1 (c)',
                 'generator_runs': 'bcheck488+layout488', 'batch': s['reason'].split(' ')[0] if s['status'] == 'done' else '', 'status': s['status']})
with open(A + 'TRIAGE.tsv', 'w') as o:
    o.write('\t'.join(hdr) + '\n' + ''.join('\t'.join(r.get(k, '') for k in hdr) + '\n' for r in rows))
print(len(rows), 'rows;', sum(1 for r in rows if r['address'] in st), 'updated / added')
