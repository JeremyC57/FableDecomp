#!/usr/bin/env python3
"""tchg491.py <batch>: TABLE_CHANGES.tsv for a finalized self-retype batch (ACCEPT rows only: rows.txt / selfren.tsv after finalize491).
For each self (address, old, new): every rebuild/oracles/reloc_bindings.tsv line `old <TAB> target <TAB> witness`:
  - target == the self and the witness is a row of the batch -> `replace old -> new` (same target, same witness);
  - target == the self and the witness is NOT a batch row -> printed as STALE_WITNESS (the census said the witness does not name the old
    spelling; mkspec491 holds such units, so none is expected);
  - another target -> printed as OTHER_TARGET (not touched).
A line already binding the NEW spelling to the self is left as it is (its caller resolves by it once the self defines the new name).
Writes batches/<b>/TABLE_CHANGES.tsv (action symbol target witness note) and HAND_TABLE_CHANGES.tsv (header only)."""
import sys, os
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
b = sys.argv[1]; B = W + '/batches/' + b
rows = set(open(B + '/rows.txt').read().split())
sren = [l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()]
rb = [l.rstrip('\n').split('\t') for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8') if l.strip()]
out = []; warn = []
for a, old, new in sren:
    for f in rb:
        if len(f) < 3 or f[0] != old: continue
        if f[1].lower() != a: warn.append('OTHER_TARGET %s %s %s' % (old, f[1], f[2])); continue
        if f[2].lower() in rows: out.append('replace\t%s -> %s\t%s\t%s\tNF568 %s: self retype unit %s (witness in the unit)' % (old, new, f[1], f[2], b, a))
        else: warn.append('STALE_WITNESS %s %s %s' % (old, f[1], f[2]))
open(B + '/TABLE_CHANGES.tsv', 'w').write('action\tsymbol\ttarget\twitness\tnote\n' + ''.join(x + '\n' for x in out))
if not os.path.exists(B + '/HAND_TABLE_CHANGES.tsv'): open(B + '/HAND_TABLE_CHANGES.tsv', 'w').write('action\tsymbol\ttarget\twitness\tnote\n')
print(b, 'replaces', len(out)); [print(' ', x) for x in warn]
