#!/usr/bin/env python3
"""dtorsym481.py <batch> <row...>: for the destructor-call shape (first gated in round 2), list every symbol of the HEAD and the new
object that names a scalar / vector deleting destructor (??_G / ??_E), a vftable (??_7) or a destructor (??1). OK when the new object adds
none of ??_G / ??_E / ??_7 over HEAD (the qualified call `p->Q::~Q()` must not pull the class's deleting destructor or its vftable)."""
import sys, os, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]
for a in sys.argv[2:]:
    out = {}
    for k in 'hn':
        o = glob.glob('%s/work/wd_%s%s/*/*/%s/%s.obj' % (W, b, k, a, a))
        out[k] = {n for _, n, v, sec, typ, scl in nf.coff(o[0])[1] if n.startswith(('??_G', '??_E', '??_7', '??1'))} if o else None
    if out['h'] is None or out['n'] is None: print(a, 'NO_OBJECT'); continue
    add = {x for x in out['n'] - out['h'] if x.startswith(('??_G', '??_E', '??_7'))}
    print(a, 'OK' if not add else 'ADDS', 'head', sorted(out['h']), 'new', sorted(out['n']), ('added ' + ' '.join(sorted(add))) if add else '')
