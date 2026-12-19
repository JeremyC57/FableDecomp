#!/usr/bin/env python3
"""account.py : ACCOUNT.tsv = every list item with its state. a = in a gated+reported kit, b = cleared at HEAD, c = hold, w = kit in work, - = open.
Sources: kits/*/KIT.tsv + kits/STATUS.tsv (kit, state, note), holds.tsv (addr, state, note)."""
import glob, csv, collections, os
os.chdir(os.path.dirname(os.path.abspath(__file__)) + '/..')
st = {q[0]: q[1:] for q in (l.split('\t') for l in open('kits/STATUS.tsv').read().splitlines() if l)}
acc = {}
for k in glob.glob('kits/*/KIT.tsv'):
    kit = k.split('/')[1]
    for l in open(k).read().splitlines()[1:]:
        a = l.split('\t')[0]; s = st.get(kit, ['-', 'kit dir only'])
        acc[a] = (s[0], kit, s[1])
if os.path.exists('holds.tsv'):
    for l in open('holds.tsv').read().splitlines():
        q = l.split('\t')
        if len(q) >= 3 and q[0] not in acc or (len(q) >= 3 and acc[q[0]][0] in '-'): acc[q[0]] = (q[1], '', q[2])
rows = list(csv.DictReader(open('open.tsv'), delimiter='\t')); n = collections.Counter()
with open('ACCOUNT.tsv', 'w') as f:
    f.write('addr\tgroup\tstate\tkit\tnote\n')
    for r in rows:
        s = acc.get(r['addr'], ('-', '', '')); n[s[0]] += 1
        f.write('%s\t%s\t%s\t%s\t%s\n' % (r['addr'], r['group'], s[0], s[1], s[2]))
print(dict(n), 'of', len(rows))
