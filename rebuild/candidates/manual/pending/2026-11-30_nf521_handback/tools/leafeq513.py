#!/usr/bin/env python3
"""leafeq513.py <wd_h> <wd_n> <renames.tsv> <addr>=<leaf symbol>...: leaf raw-equal for rows with no `// Leaf:` line (leaf from the rec
dump): the section defining the leaf in HEAD v new: bytes equal, characteristics equal, relocation list (offset, type, symbol) equal with
the HEAD symbols renamed old -> new. Prints RAW_EQUAL / DIFF per row (no bytes)."""
import sys, os
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'hp18tools'))
import pk_all as K
wh, wn, rn = sys.argv[1:4]
ren = {}
for l in open(rn):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 3: ren[q[1]] = q[2]
def sec(o, leaf):
    syms, secs, raw, relocs = K.coff(o)
    e = [s for s in syms.values() if s['name'] == leaf and s['sec'] > 0]
    if not e: return None
    n = e[0]['sec']; return raw(n), secs[n]['flags'], relocs(n)
for arg in sys.argv[4:]:
    a, leaf = arg.split('=', 1)
    p = lambda w: f'{w}/{a[0:2]}/{a[2:4]}/{a}/{a}.obj'
    h, n = sec(p(wh), leaf), sec(p(wn), leaf)
    if not h or not n: print(a, 'NO_LEAF', bool(h), bool(n)); continue
    hr = [(o, ren.get(s, s), t) for o, s, t in h[2]]
    ok = h[0] == n[0] and h[1] == n[1] and hr == n[2]
    print(a, 'RAW_EQUAL' if ok else 'DIFF', f'bytes_eq={h[0] == n[0]} flags_eq={h[1] == n[1]} relocs_eq_renamed={hr == n[2]} nrel={len(n[2])}')
