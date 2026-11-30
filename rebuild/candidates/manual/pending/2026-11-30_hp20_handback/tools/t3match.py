#!/usr/bin/env python3
"""t3match.py <addrs.txt> <out.tsv>: every T3_PORT_QUEUE.tsv line that names one of the addresses, matched by address in the address
or unit column (what land_scripted holds) or in the reason text only (not reserved, NF493). Columns: address match_col tag line_no text."""
import sys, re
want = set(open(sys.argv[1]).read().split()); o = open(sys.argv[2], 'w'); o.write('address\tmatch\ttag\tline\ttext\n')
for n, l in enumerate(open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8', errors='replace'), 1):
    if n == 1: continue
    f = l.rstrip('\n').split('\t')
    for a in want:
        cols = [i for i, c in enumerate(f) if re.search(r'(?:0x)?' + a + r'\b', c, re.I)]
        if not cols: continue
        kind = 'addr_or_unit' if any(i in (1, 2) for i in cols) else 'text_only'
        o.write(f"{a}\t{kind}\t{f[0]}\t{n}\t{l.strip()[:300]}\n")
