#!/usr/bin/env python3
"""fullspell481.py <agent folder>: ENTRIES.tsv spellings are cut at 160 characters; resolve each line's caller and PDB spelling to the
full symbol from rebuild/oracles/reloc_bindings.tsv (symbols bound at the target) and the tracker's status/OPEN.tsv (pdb_spelling and the
spellings column), by prefix. Writes <folder>/work/entries_full.tsv (caller kind target caller_full pdb_full source); prints misses /
ambiguous counts (NF481: 0 / 0). Run before classify481.py."""
import sys, csv, collections
A = sys.argv[1]; R = '/home/user/FableDecomp/'
rb = collections.defaultdict(set)
for l in open(R + 'rebuild/oracles/reloc_bindings.tsv'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 2: rb[f[1].lower().replace('0x', '')].add(f[0])
op = {r['target']: r for r in csv.DictReader(open(R + 'rebuild/candidates/manual/naming/status/OPEN.tsv'), delimiter='\t')}
L = [l.rstrip('\n').split('\t') for l in open(A + '/ENTRIES.tsv')][1:]
miss = amb = pmiss = 0; out = []
for c, k, t, cs, ps, src in L:
    cand = {s for s in rb.get(t, ()) if s.startswith(cs)} | {x.split(' (')[0] for x in op.get(t, {}).get('spellings', '').split(' || ') if x.startswith(cs)}
    full = cand.pop() if len(cand) == 1 else (cs if cs in cand else None)
    if not cand and full is None: miss += 1
    elif full is None: amb += 1
    pf = op.get(t, {}).get('pdb_spelling')
    if not pf or not pf.startswith(ps): pmiss += 1
    out.append([c, k, t, full or '', pf or '', src])
open(A + '/work/entries_full.tsv', 'w').write('caller\tkind\ttarget\tcaller_full\tpdb_full\tsource\n' + ''.join('\t'.join(o) + '\n' for o in out))
print('miss', miss, 'ambiguous', amb, 'pdb miss', pmiss)
