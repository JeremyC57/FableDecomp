# item 4: build one row dual driver both ways exactly as portable_twins_check does and show why vc71-row-dual fails
import sys, os
from pathlib import Path
root = Path(sys.argv[1]); drv = Path(sys.argv[2]); work = Path(sys.argv[3]); work.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(root / 'tools' / 'decomp_pipeline'))
import portable_twins_check as P
cr = P.vc71_runner(); outs = []
for defs in ([], ['/DFABLE_PORTABLE']):
    st, m = cr(drv, defs, work, full_output=True); outs.append((st, m)); print(defs or 'asm', st, len(m), 'lines; last:', repr(m[-1]) if m else '-')
(s1, o1), (s2, o2) = outs
print('identical outputs:', o1 == o2, '| last line is DONE:', bool(o1) and o1[-1].strip() == 'DONE')
if o1 != o2:
    d = [(i, x, y) for i, (x, y) in enumerate(zip(o1, o2)) if x != y]; print('first diffs:', d[:3], 'len', len(o1), len(o2))
