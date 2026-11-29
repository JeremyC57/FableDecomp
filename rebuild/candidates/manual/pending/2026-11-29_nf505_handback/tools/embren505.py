#!/usr/bin/env python3
"""embren505.py <b> (NF505, R504-1 generator fix): the rename set of a self respell must hold EVERY symbol that embeds the self's mangled
name (function-local statics `?x@?N??<self>@4...`, their guards `?$S1@?N??<self>@4IA`, string / EH labels carrying it). Run after
runpair489 (HEAD and new objects exist), before gate489. For each selfren line (a, old, new): read the compiled HEAD object's symbol table
(nf.coff), take every symbol s != old that contains `old` as a substring, derive s' = s.replace(old, new); s' must be in the new
object's symbol table, else the row is HELD (EMBED_HOLDS.tsv). Appends the derived (a, s, s', u) lines to batches/<b>/renames.tsv (once),
writes batches/<b>/EMBED_RENAMES.tsv, and lists every reloc_bindings.tsv line whose symbol embeds an old self (EMBED_TABLE.tsv): each
becomes a TABLE_CHANGES `replace s -> s'` line at finish (R504-1 'their reloc_bindings lines respelled too')."""
import sys, os, glob, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; tag = os.environ.get('EMB_TAG', b)
def obj(k, a):
    g = glob.glob('%s/work/wd_%s%s/*/*/%s/%s.obj' % (W, tag, k, a, a)); return g[0] if g else None
def syms(p): return {nm for i, nm, v, sec, t, scl in nf.coff(p)[1]} if p else set()
def scls(p): return {nm: scl for i, nm, v, sec, t, scl in nf.coff(p)[1] if sec > 0} if p else {}
sren = [l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()]
units = dict(l.rstrip('\n').split('\t')[:2] for l in open(B + '/UNITS.tsv_in') if l.strip()) if os.path.exists(B + '/UNITS.tsv_in') else {}
ren = [l.rstrip('\n').split('\t') for l in open(B + '/renames.tsv') if l.strip()]
have = {(r[0], r[1]) for r in ren}
emb, holds = [], []
TT = {}
for _l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    _q = _l.split('\t')
    if len(_q) > 2: TT.setdefault(_q[0], _q[1].lower())
for a, old, new in sren:
    h, n = syms(obj('h', a)), syms(obj('n', a)); hc = scls(obj('h', a))
    if not h or not n: holds.append((a, 'object missing (HEAD %s / new %s)' % (bool(h), bool(n)))); continue
    for s in sorted(x for x in h if x != old and old in x):
        s2 = s.replace(old, new)
        if s2 not in n: holds.append((a, 'derived %s not in the new object' % s2[:120])); continue
        emb.append((a, s, s2, TT.get(s, units.get(a, a)), str(hc.get(s, 'UND'))))   # the 4th column is the rename's target: the table's address of the embedded symbol
add = [e for e in emb if (e[0], e[1]) not in have]
with open(B + '/renames.tsv', 'a') as f:
    for e in add: f.write('\t'.join(e[:4]) + '\n')
open(B + '/EMBED_RENAMES.tsv', 'w').write('address\told_symbol\tnew_symbol\ttarget\tstorage_class\n' + ''.join('\t'.join(e) + '\n' for e in emb))
open(B + '/EMBED_HOLDS.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in holds))
olds = {old: new for a, old, new in sren}
tb = []
for l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    for o, nw in olds.items():
        if len(q) > 2 and q[0] != o and o in q[0]: tb.append((q[0], q[1], q[2], q[0].replace(o, nw)))
open(B + '/EMBED_TABLE.tsv', 'w').write('symbol\ttarget\twitness\tnew_symbol\n' + ''.join('\t'.join(x) + '\n' for x in tb))
print('embren505', b, 'selves', len(sren), 'derived', len(emb), 'added', len(add), 'holds', len(holds), 'table lines', len(tb))
