#!/usr/bin/env python3
"""purity_why.py <row.cpp>...: crawl/purity.py's grade of each row plus, per called helper header, its names, asm mnemonics,
whether the header passes the evidence rule, and the row's own `// Retail-asm:` evidence (address found? instruction found?)."""
import sys, re
sys.path.insert(0, 'tools/decomp_pipeline/crawl'); import purity as P
for f in sys.argv[1:]:
    t = open(f, encoding='utf-8').read()
    print('==', f.rsplit('/', 1)[-1], 'grade', P.classify(t))
    code = re.sub(r"/\*.*?\*/", "", t, flags=re.S); code = re.sub(r"//[^\n]*", "", code); code = re.sub(r"^\s*#[^\n]*", "", code, flags=re.M)
    ev = P._evidence(t)
    print('  row Retail-asm evidence:', repr(ev[:300]) if ev else '(none)', '| address cited:', bool(P._VA.search(ev)))
    for p, names, mnems, ok in P.included_asm_helpers(t):
        called = [n for n in names if re.search(r"(?<![A-Za-z0-9_])" + re.escape(n) + r"(?![A-Za-z0-9_])", code)]
        hit = sorted(m for m in mnems if re.search(r"(?<![A-Za-z0-9_])" + re.escape(m) + r"(?![A-Za-z0-9_])", ev, re.I))
        print('  helper', str(p).split('rebuild/include/')[-1], 'names', names, 'called', called, 'header_ok', ok,
              'mnemonics', sorted(mnems), 'named_in_row_evidence', hit)
