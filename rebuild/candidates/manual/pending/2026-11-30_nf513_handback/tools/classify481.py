#!/usr/bin/env python3
"""classify481.py: NF481 triage helper. Reads work/entries_full.tsv (ENTRIES with full spellings resolved from reloc_bindings / OPEN.tsv),
demangles both spellings with llvm-undname and writes work/classified.tsv with a shape key per line:
  ckind / pkind in {free, member, static, virtual, ctor, dtor, op, data, cdata (extern "C" data), cfast (@name@N), ccdecl (_name), vtbl, tmpl}
plus whether the PDB scope is a template, a namespace, and the caller's scope tokens."""
import subprocess, re, sys, collections
A = sys.argv[1] if len(sys.argv) > 1 else '.'
L = [l.rstrip('\n').split('\t') for l in open(A + '/work/entries_full.tsv')][1:]
syms = sorted({x for l in L for x in (l[3], l[4])})
out = subprocess.run(['llvm-undname'], input='\n'.join(syms), capture_output=True, text=True).stdout
D = {}
for b in out.strip().split('\n\n'):
    x = b.split('\n')
    if len(x) >= 2: D[x[0]] = x[1]
def kind(m):
    d = D.get(m, '')
    if m.startswith('@'): return 'cfast'
    if m.startswith('_') : return 'cdata'
    if m.startswith('??_7'): return 'vtbl'
    if m.startswith('??0') or re.match(r'\?\?\$\?0', m): return 'ctor'
    if m.startswith('??1'): return 'dtor'
    if m.startswith('??_G') or m.startswith('??_E'): return 'deldtor'
    if m.startswith('??') and not m.startswith('??$'): return 'op'
    if '(' not in d: return 'data'
    if 'virtual ' in d: return 'virtual'
    if 'static ' in d: return 'static'
    if '__thiscall' in d: return 'member'
    return 'free'
rows = []
for l in L:
    c, k, t, cs, ps, src = l
    ck, pk = kind(cs), kind(ps)
    tm = '$' in ps
    rows.append((c, k, t, ck, pk, 'T' if tm else '-', cs, ps, D.get(cs, '?'), D.get(ps, '?'), src))
with open(A + '/work/classified.tsv', 'w') as f:
    f.write('caller\tkind\ttarget\tckind\tpkind\ttmpl\tcaller_full\tpdb_full\tcaller_dem\tpdb_dem\tsource\n')
    for r in rows: f.write('\t'.join(r) + '\n')
c = collections.Counter((r[3], r[4], r[5]) for r in rows)
for kk, n in c.most_common(): print(n, *kk)
