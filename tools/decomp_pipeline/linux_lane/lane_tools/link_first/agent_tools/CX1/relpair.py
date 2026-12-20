#!/usr/bin/env python3
"""relpair.py HEAD.obj NEW.obj HEAD_LEAF_SUBSTR NEW_LEAF_SUBSTR : pair the leaf COMDATs' relocations by offset; print old<TAB>new for each differing name"""
import sys, os
sys.path.insert(0, os.environ['S'] + '/wt_cx1/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
from objeq_rename import coff
def leaf(p, sub):
    secs, syms = coff(p); d = [s for s in syms.values() if sub in s['name'] and s['sec'] > 0 and s['name'].startswith('?')]
    d = [s for s in d if secs[s['sec']-1]['size'] > 0]; assert len(d) >= 1, (p, sub)
    s = d[0]; sec = secs[s['sec']-1]; return s['name'], {o: syms[i]['name'] for o, i, t in sec['rel']}
hn, hr = leaf(sys.argv[1], sys.argv[3]); nn, nr = leaf(sys.argv[2], sys.argv[4])
print('#leaf', hn, nn)
seen = set()
for o in sorted(set(hr) | set(nr)):
    a, b = hr.get(o), nr.get(o)
    if a != b and (a, b) not in seen: seen.add((a, b)); print('%s\t%s\t+0x%x' % (a, b, o))
