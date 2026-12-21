#!/usr/bin/env python3
"""backtest.py : score the name recipes that do not depend on the landed spelling against the landed kits' RENAME.tsv (old, new, address).
Recipes scored: RTTI / table-store deleting destructor, symbol map (non-tracker sources), PDB object order (address hidden). env S, W."""
import os, sys, glob, collections, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import evidence as E
W = os.environ.get('W', os.environ['S'] + '/wt_census')
truth = {}
for f in glob.glob(W + '/rebuild/candidates/manual/pending/2026-12-*/*/RENAME.tsv'):
    for l in open(f, errors='replace').read().split('\n')[1:]:
        p = l.split('\t')
        if len(p) >= 3 and re.fullmatch(r'[0-9a-f]{8}', p[2]) and 'self' in (p[3] if len(p) > 3 else 'self'): truth[p[2]] = (p[1], p[0], f.split('/')[-2])
res = collections.Counter(); wrong = []
for a, (new, old, kit) in sorted(truth.items()):
    v = int(a, 16)
    if E.landed.get(a, {}).get('self') != new: res['superseded (HEAD self differs from the kit name)'] += 1; continue
    res['kit self renames at HEAD'] += 1
    vs = E.vslots.get(v, []); shp = E.dtor_shape(v)
    if vs and shp:
        mb = E.most_base([x[3] for x in vs]); g = '??%s%sUAEPAXI@Z' % (shp, E.td_mangle(mb)) if mb else None
        k = 'R1 rtti dtor'; ok = g == new or (g and g.replace('??_E', '??_G') == new.replace('??_E', '??_G'))
        res[k + (':right' if ok else ':wrong')] += 1
        if not ok: wrong.append((k, a, g, new, kit))
    rt = E.rdtab.get(v, [])
    if rt and shp and not vs:
        sc = {}
        for tab, slot in rt: sc.update(E.store_class(tab))
        if len(sc) == 1 and all(s == 0 for t, s in rt):
            g = '??%s%sUAEPAXI@Z' % (shp, list(sc)[0]); ok = g.replace('??_E', '??_G') == new.replace('??_E', '??_G'); res['R1b store dtor' + (':right' if ok else ':wrong')] += 1
            if not ok: wrong.append(('R1b', a, g, new, kit))
    m = E.smap.get(a)
    if m and m[0]:
        srcs = set(m[2].split(',')) - {'trk'}
        if srcs:
            tier = 'proven' if m[1] in ('P1', 'P2', 'P3', 'P1a', 'P2a') else ('cand_medium' if srcs & {'ref2', 'cdxr', 'fwe'} else 'cand_low') if m[1].startswith('CAND') else m[1]
            ok = m[0] == new; res['map %s%s' % (tier, ':right' if ok else ':wrong')] += 1
            if not ok and tier != 'cand_low': wrong.append(('map ' + tier, a, m[0], new, kit))
    save = E.addr_name.pop(a, None); sp = E.pdbaddr.pop(new, None)
    po = [p for p in E.pdb_order(a, hide=a) if p['how'] == 'pos' and not p['name'].startswith('static ')]
    if save: E.addr_name[a] = save
    if sp: E.pdbaddr[new] = sp
    nm = set(p['name'] for p in po)
    if len(nm) == 1 and (len(po) == 2 or po[0]['size_eq']):
        ok = list(nm)[0] == new; res['R5 pdb order' + (':right' if ok else ':wrong')] += 1
        if not ok: wrong.append(('R5', a, list(nm)[0], new, kit))
    pcs = E.prefix_cands([old])
    if len(pcs) == 1 and list(pcs)[0] != old:
        ok = list(pcs)[0] == new; res['R12 pdb scope name (from the old spelling)' + (':right' if ok else ':wrong')] += 1
        if not ok: wrong.append(('R12', a, list(pcs)[0], new, kit))
    res['new name in a PDB set' if E.nsets(new) else 'new name in no PDB set'] += 1
for k in sorted(res): print(res[k], k, sep='\t')
print('--- disagreements')
for w in wrong[:60]: print(*[str(x)[:110] for x in w], sep='\t')
