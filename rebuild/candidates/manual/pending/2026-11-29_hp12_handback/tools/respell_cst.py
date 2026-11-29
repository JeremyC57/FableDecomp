#!/usr/bin/env python3
"""respell_cst.py <neq_srcs.tsv> <outdir> [addr ...]: RHP6-1 wrapper respell. In each listed census row (addr src test flags; all rows
when no address is given), inside every in-TU inline wrapper definition of the five held CScriptThing slots (MsgIsKilledBy, MsgIsUsedBy,
MsgIsHitBy, MsgIsHitByWithProjectileWeapon, MsgExpressionPerformedTo), the forwarding call `PImp.Data->Name(` becomes the EQ form
`PImp->Name(` (CCountedPointer::operator->, the form of the 6 census copies that pk found EQ). The null test (`PImp.Data`) is kept, as in
the EQ copies. The inverted shape `{ if (PImp.Data) return PImp->Name(a); return false; }` (null test last) is rewritten to the EQ
copies' order `{ if (!PImp.Data) return false; return PImp->Name(a); }`. A wrapper is the text from `CScriptThing::Name(` to its first closing brace at depth 0. Nothing else is touched.
Writes <outdir>/<addr>.cpp and prints one line per row: addr  n_respelled  names. Run from the repo root with python3 -I -B."""
import sys, re, os
NAMES = ['MsgIsKilledBy', 'MsgIsUsedBy', 'MsgIsHitBy', 'MsgIsHitByWithProjectileWeapon', 'MsgExpressionPerformedTo']
tsv, out = sys.argv[1], sys.argv[2]; only = set(sys.argv[3:]); os.makedirs(out, exist_ok=True)
for ln in open(tsv):
    a, src = ln.rstrip('\n').split('\t')[:2]
    if only and a not in only: continue
    t = open(src, encoding='utf-8', newline='').read(); res = []; pos = 0; o = []
    for m in re.finditer(r'\b(?:inline|FABLE_FORCEINLINE)\s+bool\s+CScriptThing::(\w+)\s*\(', t):
        n = m.group(1)
        if n not in NAMES: continue
        i = t.index('{', m.end()); d = 0; j = i
        while True:
            c = t[j]
            if c == '{': d += 1
            elif c == '}':
                d -= 1
                if d == 0: break
            j += 1
        body = t[i:j + 1]; nb = body.replace(f'PImp.Data->{n}(', f'PImp->{n}(')
        # the inverted shape `{ if (PImp.Data) return PImp->N(a); return false; }` (17 B, NEQ at the jcc) takes the EQ copies' order
        mi = re.fullmatch(r'\{\s*if\s*\(\s*PImp\.Data\s*\)\s*return\s+PImp->' + n + r'\(([^()]*)\);\s*return\s+false;\s*\}', nb)
        if mi: nb = '{ if (!PImp.Data) return false; return PImp->' + n + '(' + mi.group(1) + '); }'
        if nb != body:
            o.append(t[pos:i]); o.append(nb); pos = j + 1; res.append(n)
    o.append(t[pos:]); nt = ''.join(o)
    open(f'{out}/{a}.cpp', 'w', encoding='utf-8', newline='').write(nt)
    print(a, len(res), ','.join(res), sep='\t')
