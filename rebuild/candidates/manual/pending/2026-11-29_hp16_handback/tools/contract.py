#!/usr/bin/env python3
"""contract.py <inc_tree> <out.tsv> <header relpath>...: the de facto contract of a shared header. For each header (e.g.
engine/CAnimComponentBase.h): every landed row source and test (build_candidates.ps1 Source / TestSource) whose text has
`#include "<header>"`; per includer, the FABLE_* macros it #defines above that include line; the contract = the macros EVERY such
includer defines first (intersection), with the includer count and the macros most of them define (>= 90%).
Writes header, n_includers, contract (all), common90. Text only (no compile). Repo root, python3 -I -B."""
import sys, os, re, collections
inc, outp = sys.argv[1:3]; hs = sys.argv[3:]
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig', errors='replace').read()
files = []
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if d.get('Source'): files.append('rebuild/src/compiled/' + d['Source'])
    if d.get('TestSource'): files.append('rebuild/tests/' + d['TestSource'])
TXT = {}
def text(f):
    if f not in TXT:
        try: TXT[f] = open(f, encoding='utf-8', errors='replace').read()
        except OSError: TXT[f] = ''
    return TXT[f]
o = open(outp, 'w'); o.write('header\tn_includers\tcontract_all\tcommon90\n')
for h in hs:
    pat = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"' + re.escape(h) + '"', re.M)
    sets = []
    for f in files:
        t = text(f); m = pat.search(t)
        if not m: continue
        sets.append(set(re.findall(r'^[ \t]*#[ \t]*define[ \t]+(FABLE_\w+)', t[:m.start()], re.M)))
    allm = set.intersection(*sets) if sets else set()
    c = collections.Counter(x for s in sets for x in s)
    c90 = sorted(x for x, n in c.items() if sets and n >= 0.9 * len(sets))
    o.write(f"{h}\t{len(sets)}\t{'+'.join(sorted(allm)) or '-'}\t{'+'.join(c90) or '-'}\n")
    print(h, len(sets), sorted(allm), c90)
