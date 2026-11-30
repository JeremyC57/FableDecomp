#!/usr/bin/env python3
"""reader_xcheck.py <xrdir> <objdir>: HP26 item 1. Compare the patched witness501's `??_7` slot reader (llvm-objdump -t / -h + llvm-readobj -r,
bounded at the next symbol) with HP25 slot_derive's (pk_all.coff, DIR32 relocs with offset >= value, unbounded), object by object."""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
xd, od = sys.argv[1:3]; c = collections.Counter(); ex = []
for fn in sorted(os.listdir(xd)):
    j = json.load(open(os.path.join(xd, fn))); a = j['addr']
    mine = {(n, k, s) for n, sl in j.get('vftables') or [] for k, s in sl}
    syms, secs, raw, relocs = K.coff(os.path.join(od, a + '.obj')); hp = set(); dirty = set()
    for s in syms.values():
        if s['sec'] > 0 and s['cls'] == 2 and s['name'].startswith('??_7'):
            for off, nm, ty in relocs(s['sec']):
                if off >= s['val']: hp.add((s['name'], (off - s['val']) // 4, nm))
    c['objects'] += 1; c['mine'] += len(mine); c['hp25'] += len(hp); c['both'] += len(mine & hp)
    if mine != hp: c['objects_differ'] += 1; ex.append((a, sorted(hp - mine)[:3], sorted(mine - hp)[:3]))
print(dict(c))
for e in ex[:20]: print('DIFF', *e)
