#!/usr/bin/env python3
"""vslot.py CLASS_MANGLED SLOT [SLOT...] : GEN3 (main 2026-12-21): name of vftable slot i of a class in the donors. Finds ??_7<class>6B@
(and ??_7<class>6B<base>@ variants) in Ego_r / FableWin publics, reads slot i (FableWin: follows an incremental-link jmp thunk) and prints
the public at the target. Scratch only (PDB-derived)."""
import os, sys, pickle, struct
S = os.environ['S']
def load_pe(p):
    d = open(p, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]
    ib = struct.unpack_from('<I', d, pe + 0x34)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]; so = pe + 24 + oh
    secs = [struct.unpack_from('<8sIIII', d, so + 40 * i) for i in range(ns)]
    def rd(va, n):
        rva = va - ib
        for nm, vs, va_, rs, ro in secs:
            if va_ <= rva < va_ + max(vs, rs): return d[ro + rva - va_: ro + rva - va_ + n]
        return None
    return rd
cls = sys.argv[1]; slots = [int(x) for x in sys.argv[2:]]
for tag, exe, pk in (('EGO_R', os.environ['EGO_R_EXE'], 'pub_EGO_R.pkl'), ('FABLEWIN', os.environ['FABLEWIN_EXE'], 'pub_FABLEWIN.pkl')):
    pub = pickle.load(open(os.path.join(S, 'symmap_cache', pk), 'rb'))[0]
    rd = load_pe(exe)
    vts = [(va, n) for va, ns in pub.items() for n, _ in ns if n.startswith('??_7' + cls + '6B')]
    for va, n in vts:
        for i in slots:
            b = rd(va + 4 * i, 4)
            if not b: continue
            t = struct.unpack('<I', b)[0]
            names = [x for x, _ in pub.get(t, [])]
            if not names:
                c = rd(t, 5)
                if c and c[0] == 0xE9: t2 = t + 5 + struct.unpack('<i', c[1:])[0]; names = [x for x, _ in pub.get(t2, [])]; t = t2
            print(tag, n, 'slot', i, hex(t), names[:3])
