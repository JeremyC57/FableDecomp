#!/usr/bin/env python3
"""warns2.py <inc> <addr>=<old_src>,<new_src> ...: static r449d warnings (SHARED_HEADER_AVAILABLE / GENERIC_STRUCT) of HEAD text v new
text against one include tree. Repo root, python3 -I -B."""
import sys, re
from pathlib import Path
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import verify_and_land as V
import naming_status as ns
ent = ns.landed_rows(); inc = Path(argv[0])
def warns(src, mod):
    w = [f'SHA {sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [inc])]
    for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", src):
        if sm.group(1) in V.GENERIC_STRUCT_NAMES and (inc / 'engine' / f'{mod}.h').exists(): w.append(f'GENERIC_STRUCT module={mod}')
    return sorted(set(w))
for arg in argv[1:]:
    a, fs = arg.split('='); o, n = fs.split(',')
    mod = ent[a].get('Module') or ''
    w0 = warns(open(o).read(), mod); w1 = warns(open(n).read(), mod)
    print(a, len(w0), len(w1), 'cleared: ' + ('; '.join(sorted(set(w0) - set(w1))) or '-'), 'added: ' + ('; '.join(sorted(set(w1) - set(w0))) or '-'), sep='\t')
