#!/usr/bin/env python3
"""census_madeup.py <addrs.txt> <out.tsv>: text + table census for gen_madeup rows (no compile).
 old_binders: reloc_bindings.tsv lines whose symbol is the OLD self spelling (witness addresses), and landed sources other than the
              row that spell `K::kmem` (another row's own stand-in of the same symbol);
 new_defs:    landed sources other than the row that define `Real::mem(` out of line, or self_symbols.tsv lines at another address
              carrying the NEW symbol (a second definition of the new name);
 new_inline:  landed sources other than the row that write an in-class body of `mem` inside a local `class|struct Real {` (a pick-any
              copy under the new name, R493-1 / R495-1).
Repo root, python3 -I -B."""
import sys, os, re, csv, collections
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows()
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
addrs = open(argv[0]).read().split()
tbl = collections.defaultdict(list)
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) > 2: tbl[f[0]].append((f[1].lower(), f[2].lower()))
selfsym = collections.defaultdict(list)
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): selfsym[r['symbol']].append(r['address'])
want = {}
for a in addrs:
    s = scr[a]; m = re.match(r'\?(\w+)@(\w+?)@@', s['self_spelling']); n = re.match(r'\?(\w+)@(\w+?)@@', s['target_symbol']) or re.match(r'\?\?0((\w+?))@@', s['target_symbol'])  # HP7: a ctor target (class, class)
    want[a] = (m.group(2), m.group(1), n.group(2), n.group(1))
pats = {a: (re.compile(r'\b' + re.escape(k) + r'\s*::\s*' + re.escape(km) + r'\s*\('), re.compile(r'^[^\n;=(]*\b' + re.escape(r) + r'\s*::\s*' + re.escape(rm) + r'\s*\([^;{]*\)\s*(?:const)?\s*\{', re.M),
            re.compile(r'(?:class|struct)\s+' + re.escape(r) + r'\b[^;]*?\{'), rm) for a, (k, km, r, rm) in want.items()}
hits = collections.defaultdict(lambda: collections.defaultdict(list))
own = {ent[a]['Source'] for a in addrs if a in ent}
by_src = {}
for x, e in ent.items(): by_src.setdefault(e['Source'], x)
for src, x in by_src.items():
    try: t = open('rebuild/src/compiled/' + src, encoding='utf-8', errors='replace').read()
    except OSError: continue
    for a, (po, pn, pc, rm) in pats.items():
        if x == a: continue
        k, km, r, _ = want[a]
        if km in t and po.search(t): hits[a]['old_src'].append(x)
        if rm in t and pn.search(t): hits[a]['new_def'].append(x)
        if rm in t and r in t:
            for m in pc.finditer(t):
                i = m.end(); d = 1
                while i < len(t) and d:
                    d += (t[i] == '{') - (t[i] == '}'); i += 1
                if re.search(r'\b' + re.escape(rm) + r'\s*\([^;{]*\)\s*(?:const)?\s*\{', t[m.end():i]): hits[a]['new_inline'].append(x); break
with open(argv[1], 'w') as o:
    o.write('address\told_table_witnesses\told_src\tnew_def\tnew_selfsym_other\tnew_inline\n')
    for a in addrs:
        s = scr[a]
        ot = sorted({w for _, w in tbl.get(s['self_spelling'], [])})
        ns_other = [x for x in selfsym.get(s['target_symbol'], []) if x != a]
        row = [a, ','.join(ot) or '-', ','.join(hits[a]['old_src']) or '-', ','.join(hits[a]['new_def']) or '-', ','.join(ns_other) or '-',
               ','.join(hits[a]['new_inline']) or '-']
        o.write('\t'.join(row) + '\n'); print('\t'.join(row)[:220])
