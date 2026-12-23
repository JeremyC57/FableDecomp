#!/usr/bin/env python3
"""emitters.py: rows whose object carries a class table of the engine list. Found in retail itself: every `imm32 == table address` in .text belongs to a
row that stores that table; plus the rows whose Leaf is the class's ??_G / ??_E, plus the objects SLOTS.tsv names. For each (table, row) the class
model the row's source uses: local (a `class X {` in the row), header (engine/X.h), unit (the row includes another row), none.
Writes tmp/EMITTERS.tsv: table, row, how, model, file."""
import bisect, collections, csv, glob, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import slottab as ST
W, T, E = ST.W, ST.T, ST.E
import claims
files = {}
for f in glob.glob(W + '/rebuild/src/compiled/*/*/*.cpp'):
    a = f[-12:-4]
    if re.match('^[0-9a-f]{8}$', a): files[a] = f
addr = sorted(int(a, 16) for a in files)
byva = collections.defaultdict(set)
for r in ST.TAB: byva[int(r['retail_address'], 16)].add(r['table'])
em = collections.defaultdict(lambda: collections.defaultdict(set))
for va, ts in byva.items():
    pat = struct.pack('<I', va); p = E.find(pat, 0x1000)
    while 0 <= p < 0xE2C000:
        va_ = p + 0x400000; i = bisect.bisect_right(addr, va_) - 1
        if i >= 0 and va_ - addr[i] < 0x4000:
            for t in ts: em[t]['%08x' % addr[i]].add('stores')
        p = E.find(pat, p + 1)
for r in csv.DictReader(open(ST.L + 'SLOTS.tsv'), delimiter='\t'):
    if r['table'] in {t['table'] for t in ST.TAB}:
        for o in r['objects'].split(): em[r['table']][o[:8]].add('SLOTS')
for r in ST.TAB: em[r['table']][r['closest_object'][:8]].add('closest')
for x in csv.DictReader(open(T + '/SLOTTAB.tsv'), delimiter='\t'):
    if x['relation'].startswith('dtor'): em[x['table']][x['fn']].add('dtor_slot')
def model(a, c, seen=()):
    """how the row's source models class c"""
    f = files.get(a)
    if not f: return 'no file', ''
    s = open(f, errors='replace').read(); n = c.split('::')[-1]; code = re.sub(r'//[^\n]*', '', s)
    out = []
    m = re.search(r'\b(class|struct)\s+(\w+::)*%s\b(_Retail|Native\w*)?[^;{()=]*\{' % n, code)
    if m: out.append('local')
    h = re.search(r'#include\s+"engine/(\w+_)?%s\.h"' % n, code)
    if h: out.append('header')
    for u in re.findall(r'#include\s+"([^"]*_[0-9a-f]{8})\.cpp"', s):
        if u[-8:] not in seen: out.append('unit:' + u[-8:])
    return ' '.join(out) or 'none', f
if __name__ == '__main__':
    rows = []
    for t in sorted(em):
        c, b = ST.pdbclass(t)
        for a in sorted(em[t]):
            m, f = model(a, c); rows.append((t, a, ' '.join(sorted(em[t][a])), m, claims.holder(a) or '', os.path.relpath(f, W) if f else ''))
    open(T + '/EMITTERS.tsv', 'w').write('table\trow\thow\tmodel\theld\tfile\n' + ''.join('\t'.join(x) + '\n' for x in rows))
    print(len(rows), 'pairs', len({x[1] for x in rows}), 'rows', collections.Counter(re.sub(':.*', '', x[3]) for x in rows)); print(collections.Counter(x[4] for x in rows))
