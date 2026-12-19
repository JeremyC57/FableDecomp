import csv, os, collections, sys, re
os.environ.setdefault('LC', '.')
src = open('dupcheck.py').read().split("cl = {r['item']")[0]; exec(src)
SELF = {}
for l in open(os.environ['FABLE_ROOT'] + '/rebuild/oracles/self_symbols.tsv', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1 and q[1]: SELF[q[0].lower()] = q[1]
for l in open('leaf_self.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) == 2: SELF[q[0]] = q[1]
D = list(csv.DictReader(open('DUPCHECK.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
def leaf_calls(o, s):
    """the copy row's self function (its graded leaf) reaches s by a relocation, i.e. s is called, not inlined into the leaf"""
    me = SELF.get(o)
    if not me: return 'no_self'
    b = body(objof(o), me)
    if not b: return 'self_not_in_obj'
    return 'leaf_relocs_to_copy' if any(r[2] == NORM.sub('#', s) for r in b[2]) else 'leaf_no_reloc_to_copy'
items = collections.defaultdict(list)
for r in D:
    if r['sub'] == 'fixed_at_head' or r['class'] not in ('D2', 'D3'): continue
    items[(r['class'], r['item'])].append(r)
ic = collections.Counter(); lc = collections.Counter(); exs = collections.defaultdict(list)
out = open('D2D3_COPIES.tsv', 'w'); out.write('item\tclass\tsymbol\thome\tcopy\tsub\tcompare\tleaf\n')
for (c, it), rs in items.items():
    blocking = [r for r in rs if 'S' in r['compare'].split()[-1]]     # copies in an LNK2005 pair (copy or home strong)
    subs = {r['sub'] for r in blocking} or {r['sub'] for r in rs}
    k = 'iii' if 'iii' in subs else 'ii' if 'ii' in subs else 'i'
    if subs == {'i'}: k = 'i'
    elif 'i' in subs and len(subs) > 1: k = 'mixed:' + '+'.join(sorted(subs))
    ic[(c, k)] += 1
    for r in rs:
        lf = leaf_calls(r['copy'], r['symbol']); lc[(c, r['sub'], lf)] += 1
        out.write('\t'.join([it, c, r['symbol'], r['home'], r['copy'], r['sub'], r['compare'], lf]) + '\n')
        if len(exs[(c, r['sub'])]) < 40: exs[(c, r['sub'])].append((it, r['symbol'], r['home'], r['copy'], r['compare'], lf, SELF.get(r['home'], ''), SELF.get(r['copy'], '')))
print('ITEMS'); [print(' ', v, k) for k, v in sorted(ic.items())]
print('COPIES x leaf'); [print(' ', v, k) for k, v in sorted(lc.items())]
import json; json.dump({'%s|%s' % k: v for k, v in exs.items()}, open('examples.json', 'w'), indent=0)
