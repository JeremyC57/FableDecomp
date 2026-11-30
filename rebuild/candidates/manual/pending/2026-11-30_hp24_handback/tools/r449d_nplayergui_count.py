#!/usr/bin/env python3
"""r449d_nplayergui_count.py <inc> <out.tsv>: RHP17-3 count only, no change to any tool. For every landed row source: the r449d warning
set as verify_and_land computes it, v the same with one scratch mapping added (a locally defined class X also maps to
engine/NPlayerGui_X.h when that header exists and the row does not include it). Lists the rows whose warning set grows, and counts
those that go from no warning (strict PASS-able) to at least one (would flip to HEADER_POLICY). Static, text only. Repo root."""
import sys, os, re
from pathlib import Path
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import verify_and_land as V
import naming_status as ns
inc, out = Path(argv[0]), argv[1]; ent = ns.landed_rows()
def base(src, mod):
    w = {f'{sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [inc])}
    for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", src):
        if sm.group(1) in V.GENERIC_STRUCT_NAMES and (inc / 'engine' / f'{mod}.h').exists(): w.add(f'GENERIC_STRUCT module={mod}')
    return w
def extra(src):
    t = V._strip_comments_and_strings(src); incs = set(V._INC_RE.findall(t)); w = set()
    for m in V._DEF_RE.finditer(t):
        sn = m.group(1); rel = f'engine/NPlayerGui_{sn}.h'
        if not (inc / 'engine' / f'{sn}.h').exists() and (inc / rel).exists() and rel not in incs: w.add(f'{sn} ({rel})')
    return w
n = grow = flip = 0; cls = {}
with open(out, 'w') as o:
    o.write('address\thead_warnings\tadded\n')
    for a, e in sorted(ent.items()):
        p = 'rebuild/src/compiled/' + e['Source']
        if not os.path.exists(p): continue
        src = open(p, encoding='utf-8', errors='replace').read(); n += 1
        w0 = base(src, e.get('Module') or ''); add = extra(src) - w0
        if add:
            grow += 1; flip += (not w0)
            for x in add: cls[x] = cls.get(x, 0) + 1
            o.write(f"{a}\t{len(w0)}\t{'; '.join(sorted(add))}\n")
print('rows', n, 'grow', grow, 'flip_from_clean', flip)
for k, v in sorted(cls.items(), key=lambda x: -x[1]): print(v, k)
