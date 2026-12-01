#!/usr/bin/env python3
"""proofmap.py <head.obj> <new.obj> old=new ...: nf.py proof with an explicit rename map (nf.py pairs sorted names, which mispairs
two simultaneous renames whose alphabetical orders cross). Every non-debug section's bytes, flags and relocations equal under the map,
and the DEF sets equal under it. No bytes printed."""
import sys, os, re, importlib.util
spec = importlib.util.spec_from_file_location('nf', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'nf.py'))
nf = importlib.util.module_from_spec(spec); spec.loader.exec_module(nf)
h, n = sys.argv[1:3]; mp = dict(x.split('=', 1) for x in sys.argv[3:])
sh, sn = nf.ext_syms(h), nf.ext_syms(n)
A_, _ = nf.coff(h); B_, _ = nf.coff(n); D = re.compile(r'^\.debug')
A_ = [s for s in A_ if not D.match(s['name'])]; B_ = [s for s in B_ if not D.match(s['name'])]
bad = []
if len(A_) != len(B_): bad.append('section count')
for x, y in zip(A_, B_):
    if x['name'] != y['name'] or x['ch'] != y['ch'] or x['data'] != y['data']: bad.append('section %s data/flags' % x['name'])
    if [(v, mp.get(s, s), t) for v, s, t in x['rel']] != y['rel']: bad.append('section %s relocs' % x['name'])
fh = {mp.get(x[4:], x[4:]) for x in sh if x.startswith('DEF ')}; fn = {x[4:] for x in sn if x.startswith('DEF ')}
uh = {mp.get(x[4:], x[4:]) for x in sh if x.startswith('UND ')}; un = {x[4:] for x in sn if x.startswith('UND ')}
if fh != fn: bad.append('DEF differ %s' % sorted(fh ^ fn))
if uh != un: bad.append('UND differ %s' % sorted(uh ^ un))
print(('ALL_EQ' if not bad else 'NOT_EQ ' + '; '.join(bad)) + ' sections=%d map=%s' % (len(B_), ' '.join('%s=%s' % kv for kv in mp.items())))
