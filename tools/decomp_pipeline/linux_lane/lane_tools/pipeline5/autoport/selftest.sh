#!/bin/bash
# selftest.sh [--reserved-only] : the safety rules of autoport and of the reservation check.
# Virtual override (needs the compiler: FABLE_VC71_ENV, FABLE_ROOT, FABLE_EXE; skipped with --reserved-only): (1) a known override
# (AP_NBQ_1 row 0x00A7D970 RemoveRegionZero) is accepted; (2) a constructed non-override is refused; (3) a real override name at the wrong
# row address is refused; (4) a known override with a parameter is accepted with the base's decorated name; (5) one parameter type
# changed is refused.
# Reservations (no compiler; PLAN6 TOOL-2), for each producer P1 / P2 / P3 / CODEX: an own record is allowed, a record of each other
# producer is refused, a plan5 RESERVED.tsv address is refused (allowed for CODEX: every line is lane CODEX), the legacy lane A address
# 0066a730 is allowed for P1 only; the alias A behaves as P1; a FABLE_PAUSE_FILES address is refused; (10) autoport.port() refuses a
# reserved address before any work (compiler mode only).
source "$(dirname "$0")/../p5env.sh"; [ "$1" = "--reserved-only" ] || p5_compiler; cd "$FABLE_ROOT" || exit 1
export P5_SELFTEST_MODE=$1 P5DIR
python3 - <<'P'
import sys, os, csv, glob, re, subprocess
A = os.environ['P5DIR'] + '/autoport' if os.environ.get('P5DIR') else None
HERE = os.path.abspath(os.path.join(os.environ['FABLE_ROOT'], 'tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/autoport'))
A = A or HERE; sys.path.insert(0, A); sys.path.insert(0, os.path.dirname(A)); import p5cfg as C
ok = True
full = os.environ.get('P5_SELFTEST_MODE') != '--reserved-only'
if full:
    import autoport as AP
    tmp = C.WORK + '/selftest'; os.makedirs(tmp, exist_ok=True)
    prel = ['#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE', '#include "engine/CNavBlockedQuadTreeNode.h"']
    tu = tmp + '/selftest_pp.cpp'; open(tu, 'w').write('\n'.join(prel) + '\n')
    pp = AP.cpp(tu, [])
    prel2 = ['#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE', '#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS', '#define FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30', '#include "stlport/fable_map.h"', '#include "engine/CNavBlockedQuadTreeNode.h"']
    open(tu, 'w').write('\n'.join(prel2) + '\n'); pp2 = AP.cpp(tu, [])
    def run(label, sym, addr, expect, why='', two=False):
        global ok
        try: r = ('ACCEPT', str(AP.prove_override(pp2 if two else pp, AP.parse_sym(sym), addr, prel2 if two else prel, [], tmp + '/o')))
        except AP.Left as e: r = ('REFUSE', e.reason + ': ' + e.detail)
        good = r[0] == expect and why in r[1]; ok &= good; print('%s %s -> %s %s' % ('ok  ' if good else 'FAIL', label, r[0], r[1][:230]))
    CI = '?ConvertIndexesToPointers@CNavBlockedQuadTreeNode@@MAEXABV?$map@JPAVCANavQuadTreeNode@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@@3@@std@@@Z'
    run('1 known override', '?RemoveRegionZero@CNavBlockedQuadTreeNode@@MAE_NXZ', '00a7d970', 'ACCEPT', '?RemoveRegionZero@CANavQuadTreeNode@@')
    run('2 constructed non-override', '?AutoportBogusVirtual@CNavBlockedQuadTreeNode@@UAEXXZ', '00a7d970', 'REFUSE', 'virtual_not_an_override')
    run('3 override name, row not in the vftable', '?RemoveRegionZero@CNavBlockedQuadTreeNode@@MAE_NXZ', '00a7d900', 'REFUSE', 'virtual_slot')
    run('4 known override with a parameter', CI, '00a7d980', 'ACCEPT', '?ConvertIndexesToPointers@CANavQuadTreeNode@@', True)
    run('4b its map value type changed (const CANavQuadTreeNode*)', CI.replace('JPAVCANavQuadTreeNode', 'JPBVCANavQuadTreeNode'), '00a7d980', 'REFUSE', 'virtual_signature_mismatch', True)
    run('5 one parameter type changed (long& for unsigned long&)', '?GetMemoryUsage@CNavBlockedQuadTreeNode@@UBEKAAK00AAJ@Z', '00a7d970', 'REFUSE', 'virtual_signature_mismatch')
    run('5b return type changed', '?RemoveRegionZero@CNavBlockedQuadTreeNode@@MAEHXZ', '00a7d970', 'REFUSE', 'virtual_signature_mismatch')
P5 = C.P5
ra = [l.split('\t')[1] for l in open(P5 + '/RESERVED.tsv') if l.startswith('address\t')][0]
fa = '0066a730'                                       # a lane A (P1) assign address
PROBE = r"""
import sys, os, json; sys.path.insert(0, sys.argv[1]); import reserved as R
out = {}
own = R.owners()
mine = [a for a, (p, s) in sorted(own.items()) if p == R.LANE]
out['own_free'] = next((a for a in mine if R.why(a) is None), None)
out['own_n'] = len(mine)
for p in R.C.PRODUCERS:
    if p != R.LANE:
        x = next((a for a, (q, s) in sorted(own.items()) if q == p), None); out['other_' + p] = (x, R.why(x) if x else None)
for a in sys.argv[2:]: out[a] = R.why(a)
out['source'] = R._c.get('source')
print(json.dumps(out))
"""
def probe(lane, extra=(), pause=''):
    e = dict(os.environ, FABLE_LANE=lane, FABLE_PAUSE_FILES=pause)
    q = subprocess.run([sys.executable, '-c', PROBE, A] + list(extra), capture_output=True, text=True, env=e)
    if q.returncode: return {'error': (q.stdout + q.stderr)[-300:]}
    return json.loads(q.stdout.strip().splitlines()[-1])
import json
def check(label, good, detail):
    global ok
    ok &= bool(good); print('%s %s -> %s' % ('ok  ' if good else 'FAIL', label, str(detail)[:170]))
for lane in ('P1', 'P2', 'P3', 'CODEX'):
    r = probe(lane, [ra, fa])
    if 'error' in r: check('lane %s probe' % lane, False, r['error']); continue
    check('lane %s own record allowed (%d owned, source %s)' % (lane, r['own_n'], r['source']), r['own_free'], r['own_free'])
    for p in ('P1', 'P2', 'P3', 'CODEX'):
        if p != lane:
            x, w = r['other_' + p]; check('lane %s %s record refused' % (lane, p), x and w and (('producer ' + p) in w or (p == 'CODEX' and 'RESERVED.tsv address CODEX' in w)), '%s %s' % (x, w))
    if lane == 'CODEX': check('lane CODEX RESERVED.tsv address (every line is lane CODEX) allowed', r[ra] is None, '%s %s' % (ra, r[ra]))
    else: check('lane %s RESERVED.tsv address refused' % lane, r[ra] and 'RESERVED' in r[ra], '%s %s' % (ra, r[ra]))
    check('lane %s legacy: 0066a730 (assign/a) %s' % (lane, 'allowed' if lane == 'P1' else 'refused'), (r[fa] is None) == (lane == 'P1'), r[fa])
ra_a = probe('A', [ra]); check('alias A = P1 refuses the RESERVED address', ra_a.get(ra) and 'RESERVED' in ra_a[ra], ra_a.get(ra, ra_a))
ca = probe('CODEX')['own_free']
pf = C.WORK + '/selftest_pause.md'; os.makedirs(C.WORK, exist_ok=True); open(pf, 'w').write('in flight: 0x%s\n' % ca.upper())
r = probe('CODEX', [ca], pf); os.unlink(pf); check('lane CODEX FABLE_PAUSE_FILES address refused', r.get(ca) and 'in flight' in r[ca], r.get(ca))
# PLAN7: FABLE_LANE_ALSO makes the other Claude producers' records own; CODEX records and RESERVED lines stay refused
def probe_also(lane, also, extra=()):
    e = dict(os.environ, FABLE_LANE=lane, FABLE_LANE_ALSO=also, FABLE_PAUSE_FILES='')
    q = subprocess.run([sys.executable, '-c', PROBE, A] + list(extra), capture_output=True, text=True, env=e)
    return {'error': (q.stdout + q.stderr)[-300:]} if q.returncode else json.loads(q.stdout.strip().splitlines()[-1])
r2 = probe('P2'); r3 = probe('P3')
x2 = r2.get('own_free'); x3 = r3.get('own_free')
r = probe_also('P1', 'P2,P3', [x2, x3, ra])
if 'error' in r: check('lane P1 + ALSO P2,P3 probe', False, r['error'])
else:
    check('lane P1 + ALSO P2,P3: a P2 record allowed', x2 and r.get(x2) is None, '%s %s' % (x2, r.get(x2)))
    check('lane P1 + ALSO P2,P3: a P3 record allowed', x3 and r.get(x3) is None, '%s %s' % (x3, r.get(x3)))
    x, w = r['other_CODEX']; check('lane P1 + ALSO: CODEX record still refused', x and w, '%s %s' % (x, w))
    check('lane P1 + ALSO: RESERVED.tsv address still refused', r.get(ra) and 'RESERVED' in r[ra], r.get(ra))
q = subprocess.run([sys.executable, '-c', PROBE, A], capture_output=True, text=True, env=dict(os.environ, FABLE_LANE='CODEX', FABLE_LANE_ALSO='P1'))
check('FABLE_LANE_ALSO refused for CODEX', q.returncode != 0 and 'FABLE_LANE_ALSO' in q.stdout + q.stderr, (q.stdout + q.stderr)[-120:])
if full:
    try: AP.port(ra if C.LANE != 'CODEX' else fa, '?X@Y@@QAEXXZ', tmp + '/o'); g = False; m = 'not refused'
    except AP.Left as e: g = e.reason == 'reserved'; m = e.reason + ': ' + e.detail
    ok &= g; print('%s 10 port() of a reserved address -> %s' % ('ok  ' if g else 'FAIL', m))
    import shutil; shutil.rmtree(tmp, ignore_errors=True)
print('SELFTEST_PASS' if ok else 'SELFTEST_FAIL')
P
