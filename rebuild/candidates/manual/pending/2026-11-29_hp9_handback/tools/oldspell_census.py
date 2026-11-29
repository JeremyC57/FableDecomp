#!/usr/bin/env python3
"""oldspell_census.py <out.tsv> <addr=K::M> ...: RHP6-2 old-spelling candidates for a respelled self. A landed row (other than the self)
is a candidate binder of the old spelling at the target when its text names scope K and member M (K and M as words) AND it can reach
the target: it names the target address (hex, any case, with or without 0x) or is a reloc_bindings.tsv witness of any line whose target
is the address. Every table line of the target is listed too. Candidates are then compiled and read (what the object binds at the
target); this tool only lists them. Repo root, python3 -I -B."""
import sys, re, collections
sys.path.insert(0, 'tools/decomp_pipeline'); out = sys.argv[1]; specs = sys.argv[2:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows()
tbl = collections.defaultdict(list)
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) > 2: tbl[f[1].lower().replace('0x', '')].append((f[0], f[2].lower().replace('0x', '')))
o = open(out, 'w'); o.write('target\tkind\trow\tdetail\n')
texts = {}
for a, e in ent.items():
    try: texts[a] = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read()
    except OSError: pass
for sp in specs:
    a, km = sp.split('='); K, M = km.split('::')
    for sym, wit in tbl.get(a, []): o.write(f'{a}\ttable\t{wit}\t{sym}\n')
    wits = {w for _, w in tbl.get(a, [])}
    n = 0
    for r, t in texts.items():
        if r == a: continue
        if not (re.search(r'\b' + K + r'\b', t) and re.search(r'\b' + M + r'\b', t)): continue
        n += 1
        if re.search(r'(?:0x)?' + a + r'\b', t, re.I) or r in wits: o.write(f'{a}\tcandidate\t{r}\tnames K, M and the target\n')
    o.write(f'{a}\ttext_K_M_only\t-\t{n} rows name {K} and {M} but neither the target nor a table line of it\n')
