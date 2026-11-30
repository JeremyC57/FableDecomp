#!/usr/bin/env python3
"""undscan.py <out.tsv> <obj...>: the compile-only old-spelling census. For each object, every exact old self symbol (the list below,
item 1 units) it references UNDEFINED (a relocation to it can bind a retail target only through an undefined reference) or defines
(its own stand-in). An object with neither cannot bind the old spelling at any target. objdump -t, no bytes."""
import sys, subprocess, os
OLD = {'?Transfer@S@@QAEXPAVCPersistContext@@@Z': '004dec1c,004ddb66', '?AddExclusiveObserver@CObservable@@QAEXPAVCObserver@@@Z': '00aaf590',
       '?M@S@@QAEHI@Z': '0049d910', '?M@S@@QAEXHH@Z': '00929e80', '?Hook@T@@QAEXHH@Z': '00633400',
       '?OnPostParentRelocation@CLandscapeBackgroundSubNodeSplitBranch@@QAEXPAVCLandscapeBackgroundTreeNode@@@Z': '007e33a0', '?Init@T@@QAEPAU1@XZ': '009f8b10'}
o = open(sys.argv[1], 'w'); o.write('object\tsymbol\ttargets\tkind\n'); n = 0
for p in sys.argv[2:]:
    n += 1
    for l in subprocess.run(['objdump', '-t', p], capture_output=True, text=True).stdout.splitlines():
        s = l.split()[-1] if l.split() else ''
        if s in OLD: o.write(f'{os.path.basename(p)}\t{s}\t{OLD[s]}\t{"UND" if "(sec  0)" in l else "DEF"}\n')
print('objects', n)
