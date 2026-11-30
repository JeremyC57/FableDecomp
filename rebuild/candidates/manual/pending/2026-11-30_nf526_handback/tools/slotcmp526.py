#!/usr/bin/env python3
"""slotcmp526.py <grade.json>...: each emitted ??_7 slot (symbol) against the retail vtable slot target (rtti-vtables-full, matched by the
RTTI type descriptor derived from the ??_7 name) and the table (reloc_bindings): IN_TABLE (pair recorded), SELF (target's landed self equals
the symbol), NEW (pair absent; the target's landed self shown). Read-only."""
import json, sys, collections
R = '/home/user/FableDecomp'
vt = collections.defaultdict(dict)
for l in open(f'{R}/rebuild/manifest/rtti-vtables-full.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 5 and q[4] == '0': vt[q[5]][int(q[2])] = q[3]
tab = set(); bysym = collections.defaultdict(set)
for l in open(f'{R}/rebuild/oracles/reloc_bindings.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 2: tab.add((q[0], q[1])); bysym[q[0]].add(q[1])
ss = {}
for l in open(f'{R}/rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: ss[q[0]] = q[1]
for f in sys.argv[1:]:
    d = json.load(open(f))
    for name, slots in d.get('vftables', []):
        td = '.?AV' + name[4:-4] + '@'
        r = vt.get(td)
        if r is None: print(f, name, 'NO_RETAIL_VTABLE', td); continue
        n = collections.Counter()
        for i, s in slots:
            t = r.get(i, '-')
            k = 'IN_TABLE' if (s, t) in tab else ('SELF' if ss.get(t) == s else 'NEW')
            n[k] += 1
            if k == 'NEW': print('  NEW', name, i, s, t, 'self=' + ss.get(t, '-'), 'sym_elsewhere=' + ','.join(sorted(bysym.get(s, ())))[:60])
        print(f.split('/')[-1], name, 'retail_slots', len(r), 'emitted', len(slots), dict(n))
