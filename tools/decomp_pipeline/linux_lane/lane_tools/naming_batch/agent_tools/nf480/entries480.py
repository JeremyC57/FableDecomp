#!/usr/bin/env python3
"""entries480.py: NF480 ENTRIES.tsv (spellings cut at 160 chars) -> work/census_f.tsv (row, target, wrong, pdb, ident) with FULL
spellings: the wrong spelling is taken from reloc_bindings.tsv (target match + prefix) or from the tracker OPEN.tsv spellings column
(target match + prefix); the PDB spelling from OPEN.tsv. Lines whose full spelling cannot be found go to work/entries_unresolved.tsv."""
import csv, re, collections, sys, os
R = '/home/user/FableDecomp'; A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
csv.field_size_limit(10**9)
op = {r['target']: r for r in csv.DictReader(open(A + '/tracker_head/OPEN.tsv'), delimiter='\t')}
tab = collections.defaultdict(set)
for r in csv.DictReader(open(R + '/rebuild/oracles/reloc_bindings.tsv'), delimiter='\t'): tab[r['target']].add(r['symbol'])
def ident(s):
    m = re.match(r'^\?\?[0-1]\??\$?(\w+)@', s)
    if m: return m.group(1)
    if s.startswith('??'): return 'operator'
    m = re.match(r'^\?(\w+)@', s)
    if m: return m.group(1)
    m = re.match(r'^[_@]?(\w+?)(@\d+)?$', s)
    return m.group(1) if m else ''
out = []; bad = []
for e in csv.DictReader(open(A + '/ENTRIES.tsv'), delimiter='\t'):
    t = e['target']; o = op.get(t)
    cs = e['caller_spelling']; ps = e['pdb_spelling']
    spl = set(tab[t])
    if o: spl |= {x.split(' (')[0] for x in o['spellings'].split(' || ')}
    P = o['pdb_spelling'] if o and o['pdb_spelling'].startswith(ps) else None
    c = sorted(x for x in spl if x.startswith(cs) and x != P)
    if len(c) == 1 and P: out.append((e['caller'], t, c[0], P, ident(c[0]), e['kind']))
    else: bad.append((e['caller'], t, cs, ps, 'cands=%d pdb=%s open=%s' % (len(c), bool(P), bool(o)), e['kind']))
open(A + '/work/census_f.tsv', 'w').write(''.join('\t'.join(x[:5]) + '\n' for x in out))
open(A + '/work/census_kind.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
open(A + '/work/entries_unresolved.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in bad))
print('resolved', len(out), 'unresolved', len(bad))
