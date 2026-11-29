#!/usr/bin/env python3
"""trkdiff.py <head rec.json> <new rec.json> <spec.json> <out.tsv>: per-address tracker change HEAD -> new, with the rows / units of the spec
that touch the address (own address, or a relocation target). NEW_SPLIT = a split status in new where HEAD had none, or more spellings in
a split. Prints counts by change kind and the NEW_SPLIT lines."""
import sys, json, collections
h = json.load(open(sys.argv[1])); n = json.load(open(sys.argv[2])); spec = json.load(open(sys.argv[3])); out = sys.argv[4]
touch = collections.defaultdict(set)
for r in spec.get('rows', []):
    touch[r['addr']].add('row:' + r['addr'])
    for s, t in r['relpairs']: touch[t].add('row:' + r['addr'])
for u in spec.get('units', []):
    touch[u['addr']].add('unit:' + u['addr'])
    for s, t in u['relpairs_new'] + u['relpairs_old']: touch[t].add('unit:' + u['addr'])
c = collections.Counter(); lines = []
for t in sorted(set(h) | set(n)):
    a, b = h.get(t, {}), n.get(t, {})
    sa, sb = a.get('status', '-'), b.get('status', '-')
    na, nb = a.get('n_spellings', 0), b.get('n_spellings', 0)
    if sa == sb and na == nb and a.get('spellings') == b.get('spellings'): continue
    if sb.startswith('split') and (not sa.startswith('split') or nb > na): kind = 'NEW_SPLIT'
    elif sa.startswith('split') and not sb.startswith('split'): kind = 'SPLIT_CLOSED'
    elif sa.startswith('split') and sb.startswith('split') and nb < na: kind = 'SPLIT_NARROWED'
    else: kind = 'CHANGED'
    c[kind] += 1
    lines.append((kind, t, sa, sb, na, nb, ','.join(sorted(touch.get(t, ()))) or '-', b.get('spellings', '')[:600]))
with open(out, 'w') as o:
    o.write('kind\ttarget\thead_status\tnew_status\thead_n\tnew_n\ttouched_by\tnew_spellings\n')
    for l in lines: o.write('\t'.join(map(str, l)) + '\n')
print(dict(c))
for l in lines:
    if l[0] == 'NEW_SPLIT': print('\t'.join(map(str, l[:7])))
