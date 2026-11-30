#!/usr/bin/env python3
"""vtslots.py <obj> <vtable symbol>: the defined table's slot symbols (slot = (reloc offset - symbol value) / 4), one per line. No bytes."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
syms, secs, raw, relocs = K.coff(sys.argv[1])
t = [s for s in syms.values() if s['name'] == sys.argv[2] and s['sec'] > 0]
if not t: print('NOT_DEFINED'); sys.exit()
t = t[0]; rs = sorted((off - t['val']) // 4 for off, n, ty in relocs(t['sec']) if off >= t['val'])
m = {(off - t['val']) // 4: n for off, n, ty in relocs(t['sec']) if off >= t['val']}
print('SLOTS', len(m), 'max', max(m))
for k in sorted(m): print(k, m[k])
