#!/usr/bin/env python3
"""hdrcount491.py: task 1b count. work/hdall/merged.tsv (all 1,540 signature_unique / both rows: HEADER > CLEAN > STALE > UNKNOWN from the
cap-0 stub pass, its 13-row redo, the cap-60 slow pass and the cap-40 wave passes) + work/hdall/merged_text.tsv (hdrtext491 over the
UNKNOWN_CAP rows) -> evidence/hdr_count.tsv (address, final verdict, detail) and a summary line. HEADER = parsed proof (a header edit,
listed, not done); SUSPECT = the text screen found a header declaration with the old parameter type (possible header edit);
UNKNOWN_* = not cleared (blind shapes of the text screen: wchar_t typedefs, std templates, returns, template parameters)."""
import os, csv, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
m = {r['address']: r for r in csv.DictReader(open(W + '/work/hdall/merged.tsv'), delimiter='\t')}
tx = {r['address']: r for r in csv.DictReader(open(W + '/work/hdall/merged_text.tsv'), delimiter='\t')}
out = []
for a, r in sorted(m.items()):
    v, d = r['verdict'], r['detail']
    if v == 'UNKNOWN_CAP' and a in tx:
        v, d = ('SUSPECT', tx[a]['detail']) if tx[a]['verdict'] == 'SUSPECT' else ('TEXT_CLEAN', d)
    out.append((a, v, d))
c = collections.Counter(v for _, v, _ in out)
open(W + '/evidence/hdr_count.tsv', 'w').write('address\tverdict\tdetail\n' + ''.join('%s\t%s\t%s\n' % x for x in out))
print(dict(c))
