#!/usr/bin/env python3
"""mkspec.py <unitdir> <headtag> <newtag> <out.json>: a trk_sandbox25 spec for a unit: per row of rows.txt, src = rows/<a>.cpp, relpairs from
the witness501s grade JSONs (rv/work/<tag>/grade_<a>_<a>.json; HEAD / new), head / new self from their leaves; catalog = CATALOG.tsv
names; table_add_file = HAND_TABLE_CHANGES.tsv adds (3 columns, written next to out.json)."""
import sys, json, os
U, ht, nt, out = sys.argv[1:5]; RV = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28/rv/work/'
def g(t, a):
    import glob; p = glob.glob(f'{RV}{t}/grade_{a}_*.json'); assert len(p) == 1, (t, a, p); return json.load(open(p[0]))
units = []
for a in open(U + '/rows.txt').read().split():
    h, n = g(ht, a), g(nt, a); assert n['status'].startswith(('RELOCATION_MATCH', 'MATCH')), (a, n['status'])
    units.append(dict(addr=a, src=f'{U}/rows/{a}.cpp', relpairs_old=sorted({(p[2], p[3]) for p in h['pairs']}),
                      relpairs_new=sorted({(p[2], p[3]) for p in n['pairs']}), head_symbol=h['leaf'], new_symbol=n['leaf']))
spec = dict(units=units)
if os.path.exists(U + '/CATALOG.tsv'):
    c = [l.split('\t') for l in open(U + '/CATALOG.tsv').read().splitlines()[1:] if l.strip()]
    if c: spec['catalog'] = [[q[0], q[1]] for q in c]
ht_ = U + '/HAND_TABLE_CHANGES.tsv'
if os.path.exists(ht_):
    L = [l.split('\t') for l in open(ht_).read().splitlines()[1:] if l.startswith('add\t')]
    if L:
        f = out + '.table_add.tsv'; open(f, 'w').write('symbol\ttarget\twitness\n' + ''.join('%s\t%s\t%s\n' % (q[1], q[2], q[3]) for q in L)); spec['table_add_file'] = f
json.dump(spec, open(out, 'w'), indent=1); print('SPEC_OK', out, len(units), spec.get('catalog'), spec.get('table_add_file'))
