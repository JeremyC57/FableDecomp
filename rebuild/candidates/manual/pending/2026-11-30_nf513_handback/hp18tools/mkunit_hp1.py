#!/usr/bin/env python3
"""mkunit_hp1.py <unit> <paykind> <gkind> <reason> <addr...>: a land_scripted run dir UNITS/<unit>/ (rows/, tests/, orig/, head/payload.json,
RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv) from work/pay/<paykind>/<a> (new source / test), work/pay/head/<a> (HEAD, asserted equal to the
landed source) and the graded symbols of the HEAD (work/g/head0) and new (work/g/<gkind>) objects. No bytes are written. Repo root, -I -B."""
import sys, os, json, glob, contextlib, io
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF513'
unit, pk, gk, reason = sys.argv[1:5]; addrs = sys.argv[5:]
sys.path.insert(0, W + '/tools'); import pk_all as K
V = K.V
sys.path.insert(0, 'tools/decomp_pipeline'); a0 = sys.argv; sys.argv = ['x']
import naming_status as ns
sys.argv = a0; ent = ns.landed_rows()
D = f'{W}/UNITS/{unit}'
for s in ('rows', 'tests', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
heads, res, units, ss = [], [], [], []
def gsym(kind, a, leaf):
    o = glob.glob(f'{W}/work/g/{kind}/{a}/wd/*/*/{a}/{a}.obj')[0]
    with contextlib.redirect_stderr(io.StringIO()): return V.obj_text(o, leaf)[2]
for a in addrs:
    e = ent[a]; n = json.load(open(f'{W}/work/pay/{pk}/{a}/payload.json'))['result']['authored'][0]
    h = json.load(open(f'{W}/work/pay/head/{a}/payload.json'))['result']['authored'][0]
    cur = open('/home/user/FableDecomp/rebuild/src/compiled/' + e['Source'], encoding='utf-8').read()
    assert h['source_cpp'] == cur, 'stale ' + a
    open(f'{D}/rows/{a}.cpp', 'w', encoding='utf-8').write(n['source_cpp'])
    open(f'{D}/tests/{a}_test.cpp', 'w', encoding='utf-8').write(n['test_cpp'])
    open(f'{D}/orig/{a}.cpp', 'w', encoding='utf-8').write(cur)
    if e.get('TestSource'): open(f'{D}/orig/{a}_test.cpp', 'w', encoding='utf-8').write(open('/home/user/FableDecomp/rebuild/tests/' + e['TestSource'], encoding='utf-8').read())
    heads.append(h)
    old, new = gsym('head0', a, h['leaf']), gsym(gk, a, n['leaf'])
    assert new == n['leaf'], (a, new)
    res.append((a, 'ACCEPT', old, new, reason)); units.append((a, unit)); ss.append((a, new, 'RELOCATION_MATCH', new))
json.dump({'result': {'authored': heads}}, open(f'{D}/head/payload.json', 'w'))
open(f'{D}/RESULTS.tsv', 'w').write('address\tverdict\told\tnew\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
open(f'{D}/UNITS.tsv', 'w').write('address\tunit\n' + ''.join('\t'.join(r) + '\n' for r in units))
open(f'{D}/SELF_SYMBOLS.tsv', 'w').write('address\tsymbol\tstatus\tleaf_given\n' + ''.join('\t'.join(r) + '\n' for r in ss))
print(D, len(res), [(r[0], r[2] == r[3]) for r in res])
