#!/usr/bin/env python3
"""mkunit4.py <unit> <reason> <paydir> <objcmp_dir> <addr>=<status>[,<test_changed 0|1>] ...: a land_scripted run dir UNITS/<unit>/
(rows/, tests/, orig/, head/payload.json, RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv). rows/ from HP4 rows/<a>.cpp, tests/ from
rows/<a>_test.cpp when changed else the landed test, orig/ the landed source + test, head/ the HEAD payloads (asserted equal to the
landed source), old / new self from objcmp_<a>.txt's first line. No bytes are written. Run from the repo root, python3 -I."""
import sys, os, json, shutil
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
unit, reason, pay, oc = sys.argv[1:5]; D = f'{W}/UNITS/{unit}'
for s in ('rows', 'tests', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
sys.path.insert(0, 'tools/decomp_pipeline'); argv0 = sys.argv; sys.argv = ['x']
import naming_status as ns
sys.argv = argv0; ent = ns.landed_rows()
heads, res, units, ss = [], [], [], []
for arg in sys.argv[5:]:
    a, rest = arg.split('=', 1); st, *tc = rest.split(','); tc = tc and tc[0] == '1'
    e = ent[a]; src = 'rebuild/src/compiled/' + e['Source']; tst = 'rebuild/tests/' + e['TestSource'] if e.get('TestSource') else None
    shutil.copy(f'{W}/rows/{a}.cpp', f'{D}/rows/{a}.cpp'); shutil.copy(src, f'{D}/orig/{a}.cpp')
    if tst: shutil.copy(tst, f'{D}/orig/{a}_test.cpp')
    shutil.copy(f'{W}/rows/{a}_test.cpp' if tc else tst, f'{D}/tests/{a}_test.cpp')
    h = json.load(open(f'{pay}/head/{a}/payload.json'))['result']['authored'][0]
    assert h['source_cpp'] == open(src, encoding='utf-8').read(), 'stale ' + a
    heads.append(h)
    first = open(f'{oc}/objcmp_{a}.txt').readline().strip().split(' ', 2)
    old, new = (first[2], first[2]) if first[1] == 'True' else first[2].split(' -> ')
    res.append((a, 'ACCEPT', old, new, reason)); units.append((a, unit)); ss.append((a, new, st, new))
json.dump({'result': {'authored': heads}}, open(f'{D}/head/payload.json', 'w'))
open(f'{D}/RESULTS.tsv', 'w').write('address\tverdict\told\tnew\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
open(f'{D}/UNITS.tsv', 'w').write('address\tunit\n' + ''.join('\t'.join(r) + '\n' for r in units))
open(f'{D}/SELF_SYMBOLS.tsv', 'w').write('address\tsymbol\tstatus\tleaf_given\n' + ''.join('\t'.join(r) + '\n' for r in ss))
print(D, len(res))
