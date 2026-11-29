#!/usr/bin/env python3
"""hdrpolicy_rows.py <old_inc> <new_inc> <rowsdir> <addr...>: hdrpolicy.py's static r449d check (the grader's own
shared_header_redefinitions + GENERIC_STRUCT test) for each address: HEAD's landed source against <old_inc> v the new row text
<rowsdir>/<addr>.cpp against <new_inc>. One line per address: old warnings, new warnings. Run from the repo root, python3 -I -B."""
import sys, os, re
from pathlib import Path
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import verify_and_land as V
import naming_status as ns
old, new, rd = Path(argv[0]), Path(argv[1]), argv[2]; ent = ns.landed_rows()
def warns(src, mod, inc):
    w = [f'SHARED_HEADER_AVAILABLE {sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [inc])]
    for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", src):
        if sm.group(1) in V.GENERIC_STRUCT_NAMES and (inc / 'engine' / f'{mod}.h').exists(): w.append(f'GENERIC_STRUCT module={mod}')
    return sorted(set(w))
for a in argv[3:]:
    e = ent[a]; mod = e.get('Module') or ''
    s0 = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read(); s1 = open(f'{rd}/{a}.cpp', encoding='utf-8').read()
    print(a, '|', '; '.join(warns(s0, mod, old)) or '-', '|', '; '.join(warns(s1, mod, new)) or '-')
