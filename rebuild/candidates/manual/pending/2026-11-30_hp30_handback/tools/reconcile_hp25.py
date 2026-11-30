#!/usr/bin/env python3
"""reconcile_hp25.py <SLOT_CANDIDATES.tsv> <derive dir>: HP26 item 1. Join HP25's distinct slot candidate pairs with the patched witness501
derive's slot adds on (symbol, target); give every pair on one side only a reason (PAIRS.tsv rows of the derive), residual must be 0."""
import sys, glob, collections, re
ANON = re.compile(r"\?A0x[0-9a-fA-F]{8}@")
def normsym(s): return ANON.sub("?A0x@", "??_G" + s[4:] if s.startswith("??_E") else s)
cand, dd = sys.argv[1:3]
hp = {}
for l in open(cand).read().splitlines()[1:]:
    q = l.split('\t'); hp[(q[0], q[1])] = q
add = {}
for f in sorted(glob.glob(dd + '/SLOT_TABLE_CHANGES_*.tsv')):
    for l in open(f).read().splitlines()[1:]:
        q = l.split('\t'); add[(q[1], q[2])] = q
pairs = collections.defaultdict(list)
for l in open(dd + '/PAIRS.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if q[10] == 'slot': pairs[(q[3], q[4])].append(q)
both = set(hp) & set(add); only_hp = set(hp) - set(add); only_new = set(add) - set(hp)
why = collections.Counter(); ex = collections.defaultdict(list)
addfold = collections.defaultdict(list)
for k in add: addfold[(normsym(k[0]), k[1])].append(k)
for k in sorted(only_hp):
    ps = pairs.get(k, [])
    if ps and all(p[5] == 'self_target' for p in ps): r = 'self_target (target = witness row: derive skips it as leaf pairs do)'
    elif ps and any(p[5] in ('same_witness', 'other_witness') for p in ps): r = 'in table under alias fold (??_E v ??_G or ?A0x)'
    elif addfold.get((normsym(k[0]), k[1])): r = 'deduplicated on the folded key (the other spelling of the alias pair is the add)'
    elif ps and all(p[5] == 'missing_anon' for p in ps): r = 'missing_anon (listed, not added)'
    elif not ps: r = 'not emitted by the reader'
    else: r = 'UNEXPLAINED'
    why['hp25_only: ' + r] += 1; ex[r].append(k)
for k in sorted(only_new): why['new_only: UNEXPLAINED'] += 1; ex['new_only'].append(k)
print('hp25 distinct', len(hp), 'derive adds', len(add), 'both', len(both))
for k, v in sorted(why.items()): print(v, k)
for r, ks in ex.items():
    for k in ks[:4]: print('  e.g.', r[:30], k[0][:100], k[1])
print('RESIDUAL', sum(v for k, v in why.items() if 'UNEXPLAINED' in k))
