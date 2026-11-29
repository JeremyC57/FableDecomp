#!/usr/bin/env python3
"""t3gate505.py <b> <owner wd> <thin wd>: NF505 item 3, the R503-1 object gates per (owner, thunk) of THIN.tsv, read from the objects:
  drectve   the thin row's object .drectve equals the owner's (same TU, so the expected delta is none);
  datum     the defined datum symbol `?<X>@...` (or `_<X>`): section name, size, characteristics equal owner v thin;
  defs      the external definition sets equal (the thin row defines exactly what its owner defines: `_$E1`, `_$E2`, the datum ...);
  e2        the `_$E2` section bytes and relocation list equal owner v thin (the leaf the thin row grades is the owner's own thunk).
Verdicts only, no bytes. Writes batches/<b>/evidence/T3GATE.tsv."""
import sys, os, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b, wo, wt = sys.argv[1:4]; B = W + '/batches/' + b
def obj(wd, a): p = '%s/%s/%s/%s/%s.obj' % (wd, a[:2], a[2:4], a, a); return p if os.path.exists(p) else None
def info(p):
    secs, sl = nf.coff(p); dr = b''.join(s['data'] for s in secs if s['name'] == '.drectve')
    defs = {n for i, n, v, s, t, c in sl if c == 2 and s > 0}
    def sec_of(n):
        h = [(v, s) for i, nn, v, s, t, c in sl if nn == n and s > 0]
        return secs[h[0][1] - 1] if h else None
    return secs, sl, dr, defs, sec_of
out = ['owner\tthunk\tdatum\tdrectve\tdatum_form\tdefs\te2\tverdict']
for r in csv.DictReader(open(B + '/THIN.tsv'), delimiter='\t'):
    o, t, X = r['owner'], r['thunk'], r['X']
    po, pt = obj(wo, o), obj(wt, t)
    if not po or not pt: out.append('\t'.join([o, t, X, 'NO_OBJ', '-', '-', '-', 'HOLD'])); continue
    so, slo, dro, dfo, sco = info(po); st, slt, drt, dft, sct = info(pt)
    alld = {x[1] for x in slo if x[3] > 0}   # the datum is file-static (anonymous namespace / `static`): any storage class
    ds = sorted(n for n in alld if n.startswith('?' + X + '@') or n == '_' + X)
    g1 = dro == drt
    g2 = bool(ds) and all(sct(n) and sco(n) and (sco(n)['name'], len(sco(n)['data']), sco(n)['ch']) == (sct(n)['name'], len(sct(n)['data']), sct(n)['ch']) for n in ds)
    g3 = dfo == dft
    e2o, e2t = sco('_$E2'), sct('_$E2')
    g4 = bool(e2o and e2t) and e2o['data'] == e2t['data'] and e2o['rel'] == e2t['rel']
    out.append('\t'.join([o, t, ','.join(ds) or '-', 'EQUAL' if g1 else 'DIFF', 'SAME' if g2 else 'DIFF', 'EQUAL' if g3 else 'DIFF', 'EQUAL' if g4 else 'DIFF', 'PASS' if g1 and g2 and g3 and g4 else 'HOLD']))
os.makedirs(B + '/evidence', exist_ok=True); open(B + '/evidence/T3GATE.tsv', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
