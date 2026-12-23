#!/usr/bin/env python3
"""order_units.py: units that see CEngineInternalPrimitiveBase with the two SetChildPrimitive overloads in the wrong order (branch _ATTACHED without _SETCHILDPRIMITIVE_ORDER),
found in the preprocessed text (the declaration with CEnginePrimitiveHandle& first). Writes tmp/ORDER_UNITS.tsv: row, file, calls (text outside the class declarations calls SetChildPrimitive)"""
import includers as I, re, os
H = I.INC + '/engine/CEngineInternalPrimitiveBase.h'; out = []; n = 0; import glob
for f in sorted(glob.glob(I.W + '/rebuild/src/**/*.cpp', recursive=True)):
    if H not in I.reach(f, set()): continue
    n += 1; t, e = I.pp(f, 0); m = re.search(r'class\s+(?:__declspec\(\w+\)\s*)?CEngineInternalPrimitiveBase\s*:[^{]*\{(.*?)\}\s*;', t)
    b = t[m.start():] if m else ''; d = [x for x in re.findall(r'virtual void SetChildPrimitive\s*\(([^)]*)\)', b[:9000])][:2]
    if len(d) < 2: v = 'no pair'
    else: v = 'WRONG' if 'CEnginePrimitiveHandle' in d[0] else 'right'
    calls = len(re.findall(r'(?:->|\.)\s*SetChildPrimitive\s*\(', t)); out.append((re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$', f)[1] if re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$', f) else '-', os.path.relpath(f, I.W), v, str(calls)))
open(I.R + '/tmp/ORDER_UNITS.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out)); import collections; print(n, collections.Counter(x[2] for x in out), 'WRONG with a call', sum(x[2] == 'WRONG' and x[3] != '0' for x in out))
