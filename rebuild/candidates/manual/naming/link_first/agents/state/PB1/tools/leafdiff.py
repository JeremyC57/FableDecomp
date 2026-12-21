#!/usr/bin/env python3
"""leafdiff.py head.obj new.obj head_leaf new_leaf : offset-aligned relocation target pairs that differ between the two leaf COMDATs.
Prints 'PAIR old new', 'SIZE a b', 'BYTES EQ|NEQ', 'RELOC_OFFS EQ|NEQ'."""
import sys
sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_p2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
from objeq_rename import coff, N
def leaf(path, name):
    secs, syms = coff(path)
    for s in syms.values():
        if s['name'] == name and s['sec'] > 0:
            sec = secs[s['sec'] - 1]
            return sec, syms
    return None, syms
ho, no, hl, nl = sys.argv[1:5]
hs, hy = leaf(ho, hl); ns, ny = leaf(no, nl)
if hs is None or ns is None: print('NOLEAF', hs is None, ns is None); sys.exit(1)
print('SIZE', hs['size'], ns['size']); print('BYTES', 'EQ' if hs['raw'] == ns['raw'] else 'NEQ')
hr = [(o, t, hy[i]['name']) for o, i, t in hs['rel']]; nr = [(o, t, ny[i]['name']) for o, i, t in ns['rel']]
print('RELOC_OFFS', 'EQ' if [r[:2] for r in hr] == [r[:2] for r in nr] else 'NEQ')
seen = set()
for a, b in zip(hr, nr):
    if N(a[2]) != N(b[2]) and (a[2], b[2]) not in seen: seen.add((a[2], b[2])); print('PAIR\t%s\t%s' % (a[2], b[2]))
