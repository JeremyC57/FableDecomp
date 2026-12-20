#!/usr/bin/env python3
"""syms.py OBJ [substr] : external symbols of a COFF object: D(efined, strong) / P(ick-any comdat sel 2) / Cn (other comdat sel) / U(ndefined)"""
import sys, os, struct
sys.path.insert(0, os.path.join(os.environ['W'], 'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'))
from objeq_rename import coff
secs, syms = coff(sys.argv[1]); flt = sys.argv[2] if len(sys.argv) > 2 else ''
d = open(sys.argv[1], 'rb').read(); psym = struct.unpack_from('<I', d, 8)[0]
sel = {}
for i, s in syms.items():
    if s['cls'] == 3 and s['naux'] and s['value'] == 0 and s['sec'] > 0 and s['name'] == secs[s['sec'] - 1]['name']:
        aux = d[psym + 18 * (i + 1): psym + 18 * (i + 2)]
        sel[s['sec']] = aux[14]
for i, s in syms.items():
    if s['cls'] != 2 or flt not in s['name']: continue
    if s['sec'] == 0: k = 'U'
    elif s['sec'] < 0: continue
    else:
        c = secs[s['sec'] - 1]['ch'] & 0x1000; k = 'D' if not c else ('P' if sel.get(s['sec']) == 2 else 'C%s' % sel.get(s['sec']))
    print(k, s['name'])
