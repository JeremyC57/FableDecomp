#!/usr/bin/env python3
"""hdrpolicy.py <old_inc> <new_inc> <out.tsv> [addr...]: the r449d strict-header check (verify_and_land's shared-header policy:
SHARED_HEADER_AVAILABLE and GENERIC_STRUCT warnings, which LANDVERIFY_STRICT_HEADERS=1 turns into HEADER_POLICY) for every landed
row source (or the given addresses), with the include tree <old_inc> v <new_inc>. Writes one line per row whose warning set differs:
address, old warnings, new warnings. Static: the same functions verify_and_land calls, no compile. Run from the repo root, python3 -I -B."""
import sys, os, re
from pathlib import Path
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import verify_and_land as V
import naming_status as ns
old, new, out = Path(argv[0]), Path(argv[1]), argv[2]; only = set(a.lower().replace('0x', '') for a in argv[3:])
ent = ns.landed_rows()
def warns(src, mod, inc):
    w = [f'SHARED_HEADER_AVAILABLE {sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [inc])]
    for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", src):
        if sm.group(1) in V.GENERIC_STRUCT_NAMES and (inc / 'engine' / f'{mod}.h').exists():
            w.append(f'GENERIC_STRUCT module={mod}')
    return sorted(set(w))
n = d = 0
with open(out, 'w') as o:
    o.write('address\told_warnings\tnew_warnings\n')
    for a, e in sorted(ent.items()):
        if only and a not in only: continue
        p = 'rebuild/src/compiled/' + e['Source']
        if not os.path.exists(p): continue
        src = open(p, encoding='utf-8', errors='replace').read(); mod = e.get('Module') or ''
        n += 1; w0, w1 = warns(src, mod, old), warns(src, mod, new)
        if w0 != w1: d += 1; o.write(f"{a}\t{'; '.join(w0) or '-'}\t{'; '.join(w1) or '-'}\n")
print('rows', n, 'differ', d)
