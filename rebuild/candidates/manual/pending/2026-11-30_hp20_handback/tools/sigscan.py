#!/usr/bin/env python3
"""sigscan.py <out.tsv> <addr=K::M=REGEX> ...: HP9 narrowing for the compiled old-spelling census (R491-1 / RHP6-2). A landed row
(other than the self) can emit a reference to the exact old self symbol only if its text declares member M of a global class K with
the old self's signature. Per spec, list every landed row whose text has `class|struct K` and a declaration of M matching REGEX
(the return type + parameter list of the old mangled symbol, written as a regex over whitespace-collapsed text). Those rows are then
compiled and graded (census_binds.py); the rest cannot spell the symbol. Repo root, python3 -I -B. Reads only."""
import sys, re
sys.path.insert(0, 'tools/decomp_pipeline'); out = sys.argv[1]; specs = sys.argv[2:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows(); texts = {}
for a, e in ent.items():
    try: texts[a] = re.sub(r'\s+', ' ', re.sub(r'//[^\n]*', '', open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read()))
    except OSError: pass
o = open(out, 'w'); o.write('target\tspec\tn_scope\tn_sig\trows\n')
for sp in specs:
    a, km, rx = sp.split('=', 2); K, M = km.split('::')
    scope = [r for r, t in texts.items() if r != a and re.search(r'\b(class|struct)\s+' + re.escape(K) + r'\b', t) and re.search(r'\b' + re.escape(M) + r'\s*\(', t)]
    sig = [r for r in scope if re.search(rx, texts[r])]
    o.write(f'{a}\t{km}\t{len(scope)}\t{len(sig)}\t{",".join(sorted(sig)) or "-"}\n')
