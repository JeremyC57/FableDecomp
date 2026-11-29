#!/usr/bin/env python3
"""hclosure.py <inc_tree> <out_addrs.txt> <header relpath>...: the includer closure of headers (a superset): every header of
<inc_tree> that reaches one of them through `#include "..."` lines (all branches, conditions ignored), then every landed row whose
source or test text includes one of those headers, or another row's file through `../src/compiled/` (option S / funclets, any
depth). Writes bare lowercase addresses, one per line, and prints the counts. Text only. Repo root, python3 -I -B."""
import sys, os, re, collections
inc, outp = sys.argv[1:3]; targets = set(sys.argv[3:])
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)
rev = collections.defaultdict(set)
for dp, dn, fn in os.walk(inc):
    for f in fn:
        if not (f.endswith('.h') or f.endswith('.hpp') or f.endswith('.inl')): continue
        p = os.path.join(dp, f); rel = os.path.relpath(p, inc)
        for m in INC.finditer(open(p, encoding='utf-8', errors='replace').read()):
            tgt = m.group(1)
            cand = os.path.normpath(os.path.join(os.path.dirname(rel), tgt)) if os.path.exists(os.path.join(dp, tgt)) else tgt
            rev[cand].add(rel)
reach = set(targets); todo = list(targets)
while todo:
    h = todo.pop()
    for g in rev.get(h, ()):
        if g not in reach: reach.add(g); todo.append(g)
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig', errors='replace').read(); rows = {}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if 'Address' in d and d.get('Source'):
        rows[d['Address'].lower().replace('0x', '')] = ('rebuild/src/compiled/' + d['Source'], 'rebuild/tests/' + d['TestSource'] if d.get('TestSource') else None)
bysrc = {v[0][len('rebuild/src/compiled/'):]: a for a, v in rows.items()}
hit = set(); comp = collections.defaultdict(set)
for a, (src, tst) in rows.items():
    for f in (src, tst):
        if not f or not os.path.exists(f): continue
        for m in INC.finditer(open(f, encoding='utf-8', errors='replace').read()):
            t = m.group(1)
            if t in reach: hit.add(a)
            mm = re.match(r'(?:\.\./)+src/compiled/(.+)$', t)
            if mm and mm.group(1) in bysrc: comp[bysrc[mm.group(1)]].add(a)
todo = list(hit)
while todo:
    a = todo.pop()
    for b in comp.get(a, ()):
        if b not in hit: hit.add(b); todo.append(b)
open(outp, 'w').write(''.join(a + '\n' for a in sorted(hit)))
print('headers reaching', len(reach), 'rows', len(hit))
