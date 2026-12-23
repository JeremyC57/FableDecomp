#!/usr/bin/env python3
"""pointer_reference.py: landed functions whose name differs from a PDB name only in pointer against reference (PAV/AAV, PBV/ABV ...). Run from the repo root.
Reads rebuild/oracles/self_symbols.tsv and the three PDB name sets; writes row, name used, PDB name. An exact PDB name is never reported."""
import re, collections
allp = set()
for f in ('ghidra_out/egor_pdb_names.tsv', 'ghidra_out/fablewin_pdb_names.tsv', 'ghidra_out/egod_carved_names.tsv'):
    allp |= set(re.findall(r'\?[^\s\t"]+', open(f, errors='replace').read()))
def key(s): return s[:s.find('@@')] if s.find('@@') > 0 else s
def anon(s): return re.sub(r'\?A0x[0-9a-f]{8}', '?A*', s)
def norm(s): return re.sub(r'[AP]([AB])([VU])', r'*\1\2', anon(s))
pdb = collections.defaultdict(set)
for t in allp: pdb[key(t)].add(t)
print('row\tname_used\tpdb_name')
for l in open('rebuild/oracles/self_symbols.tsv', errors='replace'):
    f = l.rstrip('\n').split('\t'); s = next((x for x in f[1:] if x.startswith('?')), None)
    if not s or s in allp or not re.fullmatch('[0-9a-f]{8}', f[0].lower()): continue
    c = sorted(t for t in pdb.get(key(s), ()) if norm(t) == norm(s) and anon(t) != anon(s))
    if c: print(f[0].lower(), s, ' | '.join(c), sep='\t')
