#!/usr/bin/env python3
"""srcs.py <addrs.txt>: one line per address: addr  source  test  compiler_flags ('-' when none), from the catalog
(naming_status.landed_rows). Run from the repo root with python3 -I -B."""
import sys
sys.path.insert(0, 'tools/decomp_pipeline'); a0 = sys.argv[1]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows()
for a in open(a0).read().split():
    e = ent.get(a)
    if not e: print(a, 'NOT_LANDED'); continue
    f = (e.get('CompilerFlags') or '').strip() or '-'
    print(a, 'rebuild/src/compiled/' + e['Source'], ('rebuild/tests/' + e['TestSource']) if e.get('TestSource') else '-', f.replace(' ', '|'), sep='\t')
