#!/usr/bin/env python3
"""status486.py: STATUS.tsv (address class method route status reason) for every pool row NF486 touched: the batch rows (RESULTS.tsv),
the step-1 / step-2 skips, the step-2 generator holds (port_gv1/gv2/gv3), and the step-3 scan rows (work/ROW_BLOCKERS.tsv, port_gscan*)."""
import os, csv, re
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
t = {r['address']: r for r in csv.DictReader(open(A + '/input/TRIAGE.tsv'), delimiter='\t')}
st = {}
def put(a, s, why):
    if a not in st or st[a][0] != 'done': st[a] = (s, why)
def port(g):
    p = A + '/work/port_%s.tsv' % g
    return {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(p)} if os.path.exists(p) else {}
for b in ('b1', 'b2', 'b3'):
    for r in csv.DictReader(open(A + '/batches/%s/RESULTS.tsv' % b), delimiter='\t'):
        put(r['address'], 'done' if r['verdict'] == 'ACCEPT' else 'skipped-hold', ('%s ACCEPT (batches/%s/RESULTS.tsv)' % (b, b)) if r['verdict'] == 'ACCEPT' else '%s HOLD: %s' % (b, r['reason'][:200]))
put('0069e980', 'skipped-hold', 'step 1 (R484-1): the landed test fails the clang precheck in its own file (explicit specialization of Get after instantiation, line 298); not D1 (not a toolchain header): RULINGS R486-2')
put('008d6da0', 'skipped-held', 'step 1 (R484-1): T3_PORT_QUEUE mention (nf305 line names it as a binder of 0x00662FA0): stay off')
put('004df6f4', 'skipped-ruling', 'step 2 (R484-5): every gate input clean (gv1 LAYOUT_OK on CSubDefClassBase.h) but the pool slot entry is CFireheartMinigameDef@0123e584:18, a SIBLING class (both derive CSubDefClassBase; RTTI has no CContextSensitiveItemDef base in CFireheartMinigameDef): the address is a folded Transfer body, so R482-2 (slot of the self\'s class) is unproven: RULINGS R486-3')
gv = {}
for g in ('gv1', 'gv2', 'gv3'): gv.update({a: (g, q) for a, q in port(g).items()})
for l in open(A + '/work/via_rows.tsv'):
    q = l.rstrip('\n').split('\t'); a = q[0]
    if q[5] or q[6] or a in ('004ebebc', '0080c3c0', '00853830'): put(a, 'skipped-held', 'T3_PORT_QUEUE mention (stay off)'); continue
    if q[4] == 'NO_HEADER': put(a, 'skipped-port', 'step 2 (R484-5): the direct base %s has no engine header (a new base header: NF322 Q2 unit)' % q[3]); continue
    if a in gv and gv[a][1][1] != 'LAYOUT_OK': put(a, 'skipped-hold', 'step 2 (R484-5) on %s under its landed includers\' define sets (%d set(s) tried): %s %s' % (q[4], 2 if a in port('gv2') else 1, gv[a][1][1], re.sub(r'/tmp/\S*/port_tmp/', '', gv[a][1][2])[:220]))
blk = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in list(open(A + '/work/ROW_BLOCKERS.tsv'))[1:]}
scan = {}
for g in ('gscan', 'gscan2', 'gscan3', 'gsx'): scan.update(port(g))
for a, q in scan.items():
    if a in st: continue
    if a in ('007da090', '00a4e150', '00b17910', '00b18720'):
        put(a, 'skipped-hold', 'step 3 scan: generator clean (%s) but a known gate failure (NF484: %s)' % (q[1], {'007da090': '.drectve gains an /alternatename', '00a4e150': 'objgate NOT_EQ (header C3DVector inline bodies differ)', '00b17910': 'landed test declares the non-virtual self', '00b18720': 'landed test declares the non-virtual self'}[a])); continue
    if a in ('004e077d', '004e1225', '005c2fe1'):
        put(a, 'skipped-hold', 'step 3 scan: clean only on the declaring base (re-parent, R484-5 bars it); on the direct base %s' % re.sub(r'/tmp/\S*/port_tmp/', '', gv.get(a, ('', ['', '', '']))[1][2])[:200]); continue
    b = blk.get(a)
    put(a, 'skipped-hold', 'step 3 scan (route B, CHAIN+RENAME+PLACEHOLDER, landed opt-ins): %s; blockers: %s' % (b[1], b[2][:260]) if b else 'step 3 scan: %s %s' % (q[1], q[2][:200]))
out = ['address\tclass\tmethod\troute\tstatus\treason']
for a in sorted(st):
    r = t.get(a, {}); out.append('\t'.join([a, r.get('class', ''), r.get('method', ''), r.get('route', '') or r.get('class_ab', ''), st[a][0], st[a][1].replace('\t', ' ')]))
open(A + '/STATUS.tsv', 'w').write('\n'.join(out) + '\n')
import collections; print(collections.Counter(v[0] for v in st.values()), len(st))
