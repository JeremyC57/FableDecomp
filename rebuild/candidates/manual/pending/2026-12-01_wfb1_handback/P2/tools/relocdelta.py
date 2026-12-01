#!/usr/bin/env python3
"""relocdelta.py <head.obj> <new.obj> <head leaf> <new leaf>: the wfb1 leaf gate. The leaf sections' bytes HEAD v new with every relocation
field (4 bytes at each relocation offset of either side) masked: MASKED_EQUAL / MASKED_DIFF, the offsets where the raw bytes differ, and the
relocation lists (offset, type, symbol) of both sides with the lines only one side has. No byte values are printed."""
import sys, os, importlib.util
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, 'objcmp569.py'), encoding='utf-8').read().split("h, n, hl, nl = sys.argv[1:5]")[0]
g = {'__file__': os.path.join(here, 'objcmp569.py'), '__name__': 'objcmp569_defs'}; exec(compile(src, 'objcmp569_defs', 'exec'), g)
h, n, hl, nl = sys.argv[1:5]
hn, hs = g['leafsec'](h, hl); nn, ns = g['leafsec'](n, nl)
print('head leaf', hn, len(hs['data'])); print('new  leaf', nn, len(ns['data']))
hd, nd = bytearray(hs['data']), bytearray(ns['data'])
raw = [i for i in range(min(len(hd), len(nd))) if hd[i] != nd[i]]
print('raw differing offsets', raw)
for a, s, t in hs['rel'] + ns['rel']:
    for k in range(4):
        if a + k < len(hd): hd[a + k] = 0
        if a + k < len(nd): nd[a + k] = 0
print('MASKED_EQUAL' if hd == nd else 'MASKED_DIFF', len(hd), len(nd))
hr = [(a, t) for a, s, t in hs['rel']]; nr = [(a, t) for a, s, t in ns['rel']]
for a, s, t in hs['rel']: print('HEAD reloc +%#x type %d %s' % (a, t, s))
for a, s, t in ns['rel']: print('NEW  reloc +%#x type %d %s%s' % (a, t, s, '' if (a, t) in hr else '   <-- NEW RELOCATION'))
gone = [x for x in hr if x not in nr]; new = [x for x in nr if x not in hr]
cover = all(any(a <= i < a + 4 for a, t in new) for i in raw)
print('relocations: HEAD %d, new %d, gained %d, lost %d; every raw difference inside a gained relocation field: %s' % (len(hr), len(nr), len(new), len(gone), cover))
