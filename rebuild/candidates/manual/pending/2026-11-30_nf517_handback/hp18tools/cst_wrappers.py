#!/usr/bin/env python3
"""cst_wrappers.py <cst_inline_srcs.txt>: for each census row (addr src test flags), every in-TU inline wrapper definition of the
six CScriptThing slot names (MsgIsKilledBy / MsgIsUsedBy / MsgIsHitBy / MsgIsHitByWithProjectileWeapon / MsgIsTalkedToBy /
MsgExpressionPerformedTo) with its form: PImp-> (EQ form), PImp.Data-> (NEQ form), local_imp, other. One TSV line per wrapper:
addr name form line_no. Run from the repo root with python3 -I -B."""
import sys, re
N = ['MsgIsKilledBy', 'MsgIsUsedBy', 'MsgIsHitBy', 'MsgIsHitByWithProjectileWeapon', 'MsgIsTalkedToBy', 'MsgExpressionPerformedTo']
for ln in open(sys.argv[1]):
    a, src = ln.split()[:2]
    for i, t in enumerate(open(src, encoding='utf-8', errors='replace').read().split('\n'), 1):
        m = re.search(r'\bCScriptThing::(\w+)\s*\(', t)
        if not m or m.group(1) not in N or t.lstrip().startswith('//'): continue
        if not re.search(r'\b(inline|FABLE_FORCEINLINE)\b', t): form = 'NOT_INLINE'
        elif re.search(r'PImp\.Data->' + m.group(1), t): form = 'PImp.Data->'
        elif re.search(r'PImp->' + m.group(1), t): form = 'PImp->'
        elif re.search(r'imp->' + m.group(1), t): form = 'local_imp'
        else: form = 'other'
        print(a, m.group(1), form, i, sep='\t')
