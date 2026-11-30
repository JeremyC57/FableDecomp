#!/usr/bin/env python3
"""full522.py <T1_STATUS.tsv> <out.tsv>: restore the 160-char-truncated spellings of the pool (run from the repo root, read only).
target_self_pdb: the unique Ego_r / FableWin / Ego_d name at the target address (Ego_d by name) that starts with the truncated text;
binder_spelling: the unique reloc_bindings.tsv symbol with (target, binder) that starts with it. Writes the same columns plus
restored (t/b flags, '!' = not unique / not found)."""
import sys
st, out = sys.argv[1:3]
byaddr = {}
for p in ('ghidra_out/egor_pdb_names.tsv', 'ghidra_out/fablewin_pdb_names.tsv'):
    for l in open(p, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1: byaddr.setdefault(q[0].lower(), set()).add(q[1])
egod = [l.split('\t')[0] for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace') if not l.startswith('#')]
tab = {}
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) == 3: tab.setdefault((q[1].lower(), q[2].lower()), set()).add(q[0])
fo = open(out, 'w'); n = [0, 0, 0, 0]
for i, l in enumerate(open(st)):
    q = l.rstrip('\n').split('\t')
    if i == 0: fo.write('\t'.join(q + ['restored']) + '\n'); continue
    fl = ''
    if len(q[2]) >= 160:
        c = {x for x in byaddr.get(q[1].lower(), ()) if x.startswith(q[2])}
        if not c: c = {x for x in egod if x.startswith(q[2])}
        if len(c) == 1: q[2] = c.pop(); fl += 't'; n[0] += 1
        else: fl += 't!'; n[1] += 1
    if len(q[4]) >= 160:
        c = {x for x in tab.get((q[1].lower(), q[3].lower()), ()) if x.startswith(q[4])}
        if len(c) == 1: q[4] = c.pop(); fl += 'b'; n[2] += 1
        else: fl += 'b!'; n[3] += 1
    fo.write('\t'.join(q + [fl or '-']) + '\n')
print('target restored %d failed %d; binder restored %d failed %d' % tuple(n))
