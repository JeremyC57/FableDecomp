#!/usr/bin/env python3
"""slotlist.py <class> : every primary-vftable slot of <class> with kind (vs its RTTI base), func, PDB-checked name (vtlib) and source,
plus the descriptive_names basis when no PDB name. Repo root."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vtlib as V
c = sys.argv[1]; va, sl = V.primary(c)
print('#', c, va, len(sl), 'base', V.base0(c), V.primary(V.base0(c))[0] if V.base0(c) else '-')
for j, f, kind, nm, src in V.slot_rows(c):
    print(f'{j}\t{f}\t{kind}\t{nm or "-"}\t{src or "-"}\t{V.DESC.get(f, "-") if not nm else ""}')
