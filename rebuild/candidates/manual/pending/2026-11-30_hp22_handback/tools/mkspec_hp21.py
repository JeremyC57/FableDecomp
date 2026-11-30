#!/usr/bin/env python3
"""mkspec_hp21.py <out.json> <addr>=<new_src>,<head_callee.tsv>,<new_callee.tsv> ... [--catalog=<CATALOG.tsv>] [--self=<addr>=<head self>=<new self>] (--self before or after its unit): trk_sandbox spec of units
(relpairs from callee.py single-object TSVs: columns tag addr symbol target ...). The catalog TSV (address catalog_name module note) goes to
spec['catalog'] as [addr, name, module] lists (the HP20 spec form)."""
import sys, json
out = sys.argv[1]; units = []; cat = []; selfs = {}
def pairs(f):
    r = []
    for l in open(f):
        c = l.rstrip('\n').split('\t')
        if len(c) > 3 and c[2] != '-' and c[3] != '-': r.append([c[2], c[3]])
    return r
for a in sys.argv[2:]:
    if a.startswith('--catalog='):
        for l in open(a.split('=', 1)[1]).read().splitlines()[1:]:
            c = l.split('\t'); cat.append([c[0], c[1]])
        continue
    if a.startswith('--self='):
        ad, hs, nsym = a[7:].split('='); selfs[ad] = (hs, nsym); continue
    addr, rest = a.split('=', 1); src, h, n = rest.split(',')
    units.append({'addr': addr, 'src': src, 'relpairs_old': pairs(h), 'relpairs_new': pairs(n)})
for u in units:
    if u['addr'] in selfs: u['head_symbol'], u['new_symbol'] = selfs[u['addr']]
d = {'units': units}
if cat: d['catalog'] = cat
json.dump(d, open(out, 'w'), indent=1); print('SPEC', out, len(units), 'units', len(cat), 'catalog')
