#!/usr/bin/env python3
"""vt7.py <obj...>: every `??_7` (vftable) / `??_R` (RTTI) symbol each object DEFINES (external, section > 0), one line per
(object basename, symbol), sorted. R487-1 definer census: run on the HEAD set and the new set and diff; a planted control object that
defines a `??_7` must show up. No bytes. Lane env, python3 -I -B."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
out = []
for p in sys.argv[1:]:
    syms, secs, raw, relocs = K.coff(p)
    for s in syms.values():
        if s['sec'] > 0 and s['cls'] == 2 and s['name'].startswith(('??_7', '??_R')): out.append(f"{os.path.basename(p)} {s['name']}")
print('\n'.join(sorted(set(out))))
