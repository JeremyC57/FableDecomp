#!/usr/bin/env python3
"""hpscan.py <old_inc> <new_inc> <regex>: every landed row (and its test) whose text matches <regex>: the static r449d
(SHARED_HEADER_AVAILABLE / GENERIC_STRUCT) warnings of the HEAD text against <old_inc> v the SAME text against <new_inc>.
Prints addr, kind (row|test), path, old warnings | new warnings, FLIP when old empty and new not. Repo root, python3 -I -B."""
import sys, os, re
from pathlib import Path
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import verify_and_land as V
import naming_status as ns
old, new, rx = Path(argv[0]), Path(argv[1]), re.compile(argv[2]); ent = ns.landed_rows()
def warns(src, mod, inc):
    w = [f'SHA {sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [inc])]
    for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", src):
        if sm.group(1) in V.GENERIC_STRUCT_NAMES and (inc / 'engine' / f'{mod}.h').exists(): w.append(f'GENERIC_STRUCT module={mod}')
    return sorted(set(w))
for a, e in sorted(ent.items()):
    mod = e.get('Module') or ''
    for kind, p in (('row', 'rebuild/src/compiled/' + e.get('Source', '')), ('test', 'rebuild/tests/' + (e.get('Test') or ''))):
        if not os.path.isfile(p): continue
        s = open(p, encoding='utf-8', errors='replace').read()
        if not rx.search(s): continue
        w0, w1 = warns(s, mod, old), warns(s, mod, new)
        print(a, kind, p, '; '.join(w0) or '-', '|', '; '.join(w1) or '-', 'FLIP' if (not w0 and w1) else ('MORE' if w1 != w0 else 'same'), sep='\t')
