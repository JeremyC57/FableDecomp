#!/usr/bin/env python3
"""ushape.py OPEN.tsv IDX.pkl OUT.tsv : for split rows, compare the self spelling with each caller spelling bound to the address
(census bindings at the index) and classify the shape mismatch:
 same_shape (only class/type tokens differ), letters (access/const/cc letters only), free_vs_member, member_vs_free, special (ctor/dtor/
 operator/template on one side), scope (same member name, other class), name (other member name, same class), other."""
import sys, re, pickle, csv, collections
op = [r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t')]
ix = pickle.load(open(sys.argv[2], 'rb')); rec, rev = ix[1], ix[2]
def parts(s):
    if not s.startswith('?'): return dict(kind='c', name=s, scope='', tail='')
    if s.startswith('??$') or s.startswith('?$'): kind = 'tmplfn'
    elif s.startswith('??'): kind = 'special'
    else: kind = None
    head, _, tail = s.partition('@@')
    ids = head.lstrip('?').split('@')
    name = ids[0]; scope = '@'.join(ids[1:])
    if kind is None:
        kind = 'free' if tail[:1] in 'YZ' or (not scope and tail[:1] in 'YZ') else 'member'
        if scope and tail[:1] in 'YZ': kind = 'nsfree'
    return dict(kind=kind, name=name, scope=scope, tail=tail)
def letters(a, b):
    return len(a) == len(b) and sum(1 for x, y in zip(a, b) if x != y) <= 2
def cls(s, x):
    if s == x: return 'same'
    p, q = parts(s), parts(x)
    if p['kind'] in ('special', 'tmplfn') or q['kind'] in ('special', 'tmplfn'):
        if p['kind'] == q['kind'] and p['name'] == q['name']: return 'special_same_kind'
        return 'special'
    if p['kind'] != q['kind']: return p['kind'] + '_vs_' + q['kind']
    if p['name'] == q['name'] and p['scope'] == q['scope']: return 'letters' if letters(p['tail'], q['tail']) else 'signature'
    if p['name'] == q['name']: return 'scope' if p['tail'] == q['tail'] else 'scope+sig'
    if p['scope'] == q['scope']: return 'name' if p['tail'] == q['tail'] else 'name+sig'
    return 'other'
w = open(sys.argv[3], 'w'); w.write('address\tgroup\tstatus\tself\tn_spell\tshapes\tspellings\n'); c = collections.Counter()
for r in op:
    if r['kit'] or not r['status'].startswith('split'): continue
    a = r['address']; s = rec.get(a, {}).get('self', '') or r['symbol']
    sp = sorted(set(x for _, x in rev.get(a, []) if x != s))
    sh = sorted(set(cls(s, x) for x in sp)) or ['no_caller_other']
    w.write('\t'.join([a, r['group'], r['status'], s, str(len(sp)), ','.join(sh), ' | '.join(sp)[:2000]]) + '\n')
    c[sh[0] if len(sh) == 1 else 'mixed']+= 1
for k, v in c.most_common(): print(v, k)
