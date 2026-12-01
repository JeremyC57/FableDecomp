#!/usr/bin/env python3
"""mkspec.py <batch dir> <out spec.json>: trk_sandbox25 spec (units) of a batch from evidence/callee/<a>_{head,new}.tsv (nf.py xr:
retail target, symbol), work/HEADLEAF.tsv (HEAD self) and the new `// Leaf:` line. Symbols the table skips ($SG, ??_C, __real) are kept as
nf.py prints them; record_bindings filters them."""
import sys, json, re, os
B, out = sys.argv[1:3]; W = os.path.dirname(os.path.dirname(B))
hl = dict(l.rstrip('\n').split('\t') for l in open(W + '/work/HEADLEAF.tsv'))
def pairs(f):
    r = []
    for l in open(f):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1 and re.fullmatch(r'[0-9a-f]{8}', q[0]): r.append([q[1], q[0]])
    return r
units = []
for a in [l.strip() for l in open(B + '/rows.txt') if l.strip()]:
    src = f'{B}/rows/{a}.cpp'; leaf = re.search(r'^// Leaf:\s*(\S+)', open(src).read(), re.M).group(1)
    units.append(dict(addr=a, src=src, relpairs_old=pairs(f'{B}/evidence/callee/{a}_head.tsv'), relpairs_new=pairs(f'{B}/evidence/callee/{a}_new.tsv'),
                      head_symbol=hl[a], new_symbol=leaf))
json.dump(dict(units=units), open(out, 'w'), indent=1); print('units', len(units))
