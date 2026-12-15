#!/usr/bin/env python3
"""catorder.py FL : the catalog-order view of the census. The catalog order is shared_gates.catalog_order()'s reading of the census tree's
rebuild/build_candidates.ps1 (69940c3a88, extracted to $FL/t69). For every symbol of PICKANY_DIFF_annot.tsv: the copy a catalog-ordered
link keeps (the first definer in catalog order; a row with no catalog entry sorts last) and whether it equals the home's copy. Writes
PICKANY_DIFF_annot_cat.tsv (two columns after home_kept: kept_catalog_order, home_kept_catalog_order) and PICKANY_DIFF_annot_catview.tsv
(the same table with kept / home_kept replaced by the catalog-order ones, causes.py's input)."""
import sys, re, collections
FL = sys.argv[1]
ps = open(FL + '/t69/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
order = [a.lower() for a in re.findall(r"\[pscustomobject\]@\{\r?\n\s*Address = '([0-9a-fA-F]{8})'", ps)]
pos = {a: i for i, a in enumerate(order)}
L = open(FL + '/PICKANY_DIFF_annot.tsv').read().splitlines(); h = L[0].split('\t')
out = ['\t'.join(h[:8] + ['kept_catalog_order', 'home_kept_catalog_order'] + h[8:])]
view = ['\t'.join(h[:6] + ['home_kept', 'kept'] + h[8:])]; C = collections.Counter()
for l in L[1:]:
    q = l.split('\t'); defs = [x.split(':') for x in q[8].split()]
    first = min(defs, key=lambda x: pos.get(x[0], 10 ** 9)); hc = q[5]
    hk = '-' if hc == '-' else ('y' if first[1] == hc else 'n'); C[(q[6], hk)] += 1
    out.append('\t'.join(q[:8] + ['%s:%s' % tuple(first), hk] + q[8:])); view.append('\t'.join(q[:6] + [hk, '%s:%s' % tuple(first)] + q[8:]))
open(FL + '/PICKANY_DIFF_annot_cat.tsv', 'w').write('\n'.join(out) + '\n'); open(FL + '/PICKANY_DIFF_annot_catview.tsv', 'w').write('\n'.join(view) + '\n')
print('catalog entries', len(order), '(address-order home_kept, catalog-order home_kept):', dict(C))
