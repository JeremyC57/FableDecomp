#!/usr/bin/env python3
"""callee568.py <batch> <selfmap.tsv>: reloc_identity.check on the HEAD and new object of each row (leaf = the row's self, retail = the
catalog bytes): differential (pairs that differ HEAD -> new) and absolute (each new (symbol, target) pair: SELF = the target's
self_symbols line, TABLE = a reloc_bindings line, else NOT_BOUND). Also re-derives every reloc_bindings line the batch rows witness
(REPRODUCES / GONE). Writes batches/<b>/evidence/callee_{diff,abs}.tsv, rederive.tsv."""
import sys, os, glob, csv
R = '/home/user/FableDecomp'; sys.path.insert(0, R + '/tools/decomp_pipeline'); os.chdir(R)
import reloc_identity as RI
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
b, sm = sys.argv[1:3]; B = W + '/batches/' + b; E = B + '/evidence'
selfs = dict(l.rstrip('\n').split('\t')[:2] for l in open(sm) if l.strip())
csv.field_size_limit(10**9)
cat = {r['address'].lower().replace('0x', ''): r for r in csv.DictReader(open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8-sig'), delimiter='\t')}
tbl = {}
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) >= 3: tbl.setdefault((f[0], f[1].lower()), []).append(f[2])
ss = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) >= 2: ss[f[0].lower()] = f[1]
diff = []; ab = []; red = []
rows = open(B + '/rows.txt').read().split()
pairsN = {}
for a in rows:
    retail = bytes.fromhex(cat[a]['bytes'])
    while retail and retail[-1] in (0xCC,): retail = retail[:-1]
    P = {}
    for k in 'hn':
        o = glob.glob('%s/work/wd_%s%s/*/*/%s/%s.obj' % (W, b, k, a, a))[0]
        leaf = selfs[a] if k == 'n' else (open(W + '/batches/' + b + '/selfmap_head.tsv').read().split(a + '\t')[1].split('\n')[0] if os.path.exists(W + '/batches/' + b + '/selfmap_head.tsv') and a + '\t' in open(W + '/batches/' + b + '/selfmap_head.tsv').read() else selfs[a])
        hard, warn, pairs = RI.check(R, os.environ.get('FABLE_OBJDUMP', 'objdump'), o, leaf, a, retail)
        P[k] = sorted({(s, '%08x' % t) for _, _, s, t in pairs})
        if hard: diff.append('%s\t%s\tHARD\t%s' % (a, k, ' | '.join(hard)[:400]))
    for x in sorted(set(P['h']) ^ set(P['n'])):
        diff.append('%s\t%s\t%s\t%s' % (a, 'lost' if x in P['h'] else 'gained', x[1], x[0]))
    for s, t in P['n']:
        v = 'SELF' if ss.get(t) == s else ('TABLE' if (s, t) in tbl else 'NOT_BOUND')
        ab.append('%s\t%s\t%s\t%s' % (a, t, v, s))
    pairsN[a] = set(P['n'])
for (s, t), ws in tbl.items():
    for w in ws:
        if w in pairsN: red.append('%s\t%s\t%s\t%s' % (s, t, w, 'REPRODUCES' if (s, t) in pairsN[w] else 'GONE'))
open(E + '/callee_diff.tsv', 'w').write('\n'.join(diff) + '\n'); open(E + '/callee_abs.tsv', 'w').write('\n'.join(ab) + '\n'); open(E + '/rederive.tsv', 'w').write('\n'.join(red) + '\n')
import collections
print('diff lines', len(diff)); print('abs', collections.Counter(x.split('\t')[2] for x in ab)); print('rederive', collections.Counter(x.split('\t')[3] for x in red))
