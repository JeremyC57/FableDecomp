#!/usr/bin/env python3
"""relsyms.py <obj> <symbol>: the relocation target symbols of the section that defines <symbol>, in offset order (no bytes)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
syms, secs, raw, relocs = K.coff(sys.argv[1])
s = [x for x in syms.values() if x['name'] == sys.argv[2] and x['sec'] > 0][0]
for r in relocs(s['sec']): print(r[1] if isinstance(r[1], str) else r)
