#!/usr/bin/env python3
"""summarize.py EVIDENCE.tsv [FAMILIES_OUT.tsv] : tier counts per recipe, and (with the second argument) the per-family verdict table."""
import csv, sys, collections, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
rows = list(csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE))
def tier(r):
    rec, fk = r['recipe'], r['fix_kind']
    if rec in ('R10_NOT_SELF', 'R10b_SELF_COPY', 'R11_BOTH_HEADER_DIFFER', 'R6_MAP_CANDIDATE'): return 'D hand / review'
    if 'model split' in fk: return 'D hand / review'
    if rec == 'R3b_UNIFY_TO_SELF': return 'D hand / review'      # VERIFY: the direction (self or caller) is not decidable by rule
    if rec in ('R9_UNIQUE_STANDIN', 'R8b_BINDER_STANDIN', 'R8c_BINDER_MODEL', 'R3b_UNIFY_TO_SELF'): return 'B mechanical, link-only name (needs the stand-in ruling)' if (fk.startswith('respell only') or fk == 'caller respell') else 'C2 link-only name, port needed'
    if fk.startswith('respell only') or fk == 'caller respell': return 'A mechanical, evidence-backed name'
    return 'C name known, port needed (generator + gate, falls back to hand)'
c = collections.Counter((tier(r), r['recipe']) for r in rows); t = collections.Counter(tier(r) for r in rows)
for k in sorted(t): print('%5d %5.1f%%  %s' % (t[k], 100.0 * t[k] / len(rows), k)); [print('        %5d %s' % (v, kk[1])) for kk, v in sorted(c.items()) if kk[0] == k]
print('binder rows needing a model split:', sum(1 for r in rows if int(r['n_binders_multi_target'])), '| clash (lower bound):', sum(1 for r in rows if r['clash']),
      '| exact binders to carry: total', sum(int(r['n_exact_binders']) for r in rows), 'addresses with any', sum(1 for r in rows if int(r['n_exact_binders'])))
if len(sys.argv) > 2:
    import evidence as E
    fam = collections.defaultdict(list)
    for r in rows:
        if r['group'].startswith('1'): fam[r['self']].append(r)
    with open(sys.argv[2], 'w') as f:
        f.write('n_open\tself\trecipes\trefs\tdistinct_shapes\tdeleting_dtor_shape\texamples\tverdict\n')
        for s, l in sorted(fam.items(), key=lambda kv: -len(kv[1]))[:52]:
            rc = collections.Counter(r['recipe'] for r in l); rf = collections.Counter(r['refs'] for r in l)
            shapes = collections.Counter(E.I['shape'].get(int(r['address'], 16)) for r in l); nd = sum(1 for r in l if E.dtor_shape(int(r['address'], 16)))
            top = rc.most_common(1)[0]
            verdict = ('one recipe (%s) covers %d%%' % (top[0], 100 * top[1] // len(l))) if top[1] >= 0.9 * len(l) else 'mixed: ' + ', '.join('%s %d' % kv for kv in rc.most_common(4))
            f.write('\t'.join([str(len(l)), s, ';'.join('%s:%d' % kv for kv in rc.most_common()), ';'.join('%s:%d' % kv for kv in rf.most_common()), str(len(shapes)), str(nd),
                               ','.join(r['address'] for r in l[:2]), verdict]) + '\n')
