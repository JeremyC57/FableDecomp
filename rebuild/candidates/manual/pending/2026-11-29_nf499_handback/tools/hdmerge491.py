#!/usr/bin/env python3
"""hdmerge491.py <out.tsv> <hdrdecl tsv>... [--text <hdrtext tsv>]: merge hdrdecl491 / hdrdecl491s outputs (a later file overrides an
earlier one per address); with --text, an UNKNOWN_CAP row that hdrtext491 screens TEXT_CLEAN becomes CLEAN_TEXT (used for the
pointer -> reference waves only; SUSPECT stays UNKNOWN_CAP)."""
import sys, csv
a = sys.argv[1:]; out = a.pop(0); txt = None
if '--text' in a: i = a.index('--text'); txt = a[i + 1]; del a[i:i + 2]
m = {}
for f in a:
    for r in csv.DictReader(open(f), delimiter='\t'): m[r['address']] = r
if txt:
    for r in csv.DictReader(open(txt), delimiter='\t'):
        if r['verdict'] == 'TEXT_CLEAN' and m.get(r['address'], {}).get('verdict') == 'UNKNOWN_CAP':
            m[r['address']]['verdict'] = 'CLEAN_TEXT'; m[r['address']]['detail'] += ' | hdrtext491 TEXT_CLEAN'
with open(out, 'w') as o:
    o.write('address\tverdict\tdetail\tlanded_self\n')
    for k in sorted(m): o.write('%s\t%s\t%s\t%s\n' % (k, m[k]['verdict'], m[k]['detail'], m[k].get('landed_self', '')))
print(len(m))
