#!/usr/bin/env python3
"""annotate.py TREE PICKANY_DIFF.tsv OUT.tsv : adds the symbol's home (the landed row whose self it is: a graded self_symbols line, else its
full `// Leaf:`), the home's copy class, and whether the address-ordered link keeps a copy equal to the home's (home_kept y / n / - when
the home emits no pick-any copy or the symbol has no landed home)."""
import sys, re
T, src, outp = sys.argv[1:4]
home = {}
for l in open(T + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2 and q[1] and q[2] in ('MATCH', 'RELOCATION_MATCH'): home.setdefault(q[1], set()).add(q[0].lower())
have = set().union(*home.values())
ps = open(T + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b)); a = kv.get('Address', '').lower()
    if not a or a in have: continue
    try: t = open(T + '/rebuild/src/compiled/' + kv.get('Source', '-'), encoding='utf-8', errors='replace').read(6000)
    except OSError: continue
    m = re.search(r'^// Leaf:\s*(\?\S+)', t, re.M)
    if m and '@' in m.group(1): home.setdefault(m.group(1), set()).add(a)
L = open(src).read().splitlines(); stats = {}
with open(outp, 'w') as f:
    f.write(L[0].replace('\tkept\t', '\thome\thome_copy\thome_kept\tkept\t') + '\n')
    for l in L[1:]:
        q = l.split('\t'); sym, kept, defs = q[0], q[4], q[5]
        cp = dict(x.split(':') for x in defs.split())
        hs = sorted(home.get(sym, set()))
        hc = next((cp[h] for h in hs if h in cp), '-')
        hk = '-' if hc == '-' else ('y' if kept.split(':')[1] == hc else 'n')
        stats[hk] = stats.get(hk, 0) + 1
        f.write('\t'.join(q[:4] + [' '.join(hs) or '-', hc, hk] + q[4:]) + '\n')
print('home_kept', stats)
