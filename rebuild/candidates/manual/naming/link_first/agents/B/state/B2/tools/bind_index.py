#!/usr/bin/env python3
"""bind_index.py ROOT CACHE OUT : (symbol, target, binder rows) at the tree's HEAD from the census cache; plus self per row."""
import sys, os
sys.path.insert(0, os.path.join(sys.argv[1], 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'))
import census_pairs as CP
P, miss = CP.pairs(sys.argv[1], sys.argv[2])
B = CP.binders(P)
with open(sys.argv[3], 'w') as f:
    for (s, t), rows in sorted(B.items(), key=lambda x: (x[0][1], x[0][0])):
        f.write(f"{s}\t{t}\t{','.join(sorted(rows))}\n")
with open(sys.argv[3] + '.self', 'w') as f:
    for a in sorted(k for k in P if '#' in k): f.write(f"{a[:8]}\t{P[a]}\n")
open(sys.argv[3] + '.miss', 'w').write('\n'.join(miss) + '\n')
print(len(B), 'pairs', len(miss), 'rows without cache')
