#!/usr/bin/env python3
# port2.py FILE STRUCT[,STRUCT] FROM=>TO ... : remove local result-container model structs (with the comment lines above), include
# stlport/fable_containers.h, and apply text replacements (in order)
import sys, re
p, structs, *reps = sys.argv[1:]
t = open(p).read(); L = t.split('\n')
for sname in [s for s in structs.split(',') if s]:
    idx = [i for i, l in enumerate(L) if re.match(r'(template\s*<[^>]*>\s*)?struct ' + sname + r'\b', l)]
    assert len(idx) == 1, (sname, idx)
    s = idx[0]
    if L[s-1].startswith('template'): s -= 1
    while L[s-1].startswith('//'): s -= 1
    e = idx[0]
    while L[e] != '};': e += 1
    del L[s:e+1]
t = '\n'.join(L)
if 'stlport/fable_containers.h' not in t:
    t = t.replace('#include "engine/CThingSearchTools.h"', '#include "stlport/fable_containers.h"\n#include "engine/CThingSearchTools.h"', 1)
for r in reps:
    a, b = r.split('=>')
    assert a in t, a
    t = t.replace(a, b)
t = re.sub(r'\n\n\n+', '\n\n', t)
open(p, 'w').write(t)
