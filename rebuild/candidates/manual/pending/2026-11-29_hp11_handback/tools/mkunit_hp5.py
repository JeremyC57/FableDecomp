#!/usr/bin/env python3
"""mkunit_hp5.py <unit> <reason> <paydir> <objcmp dir> <grades done.txt> <addr...>: a land_scripted run dir UNITS/<unit>/ (rows/, tests/,
orig/, head/payload.json, RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv) from HP5's rows/ and <paydir>/{head,new}/<addr>/payload.json. The
graded symbols come from the objcmp evidence (first line), the status from the final grade line. tests/ holds the landed test unchanged
(no test changes). orig/ = the landed source and test (HEAD). No bytes are written. Run from the repo root, python3 -I -B."""
import sys, os, json, shutil
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
name, reason, pay, ocd, done = argv[:5]; addrs = argv[5:]; D = f'{W}/UNITS/{name}'; ent = ns.landed_rows()
for s in ('rows', 'tests', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
st = {l.split()[0]: l.split()[3] for l in open(done) if len(l.split()) > 4}
heads, res, units, ss = [], [], [], []
for a in addrs:
    e = ent[a]; src = 'rebuild/src/compiled/' + e['Source']; tst = 'rebuild/tests/' + e['TestSource'] if e.get('TestSource') else None
    shutil.copy(f'{W}/rows/{a}.cpp', f'{D}/rows/{a}.cpp'); shutil.copy(src, f'{D}/orig/{a}.cpp')
    if tst: shutil.copy(tst, f'{D}/orig/{a}_test.cpp'); shutil.copy(tst, f'{D}/tests/{a}_test.cpp')
    h = json.load(open(f'{pay}/head/{a}/payload.json'))['result']['authored'][0]
    assert h['source_cpp'] == open(src, encoding='utf-8').read(), 'stale ' + a
    n = json.load(open(f'{pay}/new/{a}/payload.json'))['result']['authored'][0]
    assert n['source_cpp'] == open(f'{W}/rows/{a}.cpp', encoding='utf-8').read(), 'new payload stale ' + a
    heads.append(h)
    first = open(f'{ocd}/objcmp_{a}.txt').readline().strip().split(' ', 2)
    old, new = (first[2], first[2]) if first[1] == 'True' else first[2].split(' -> ')
    res.append((a, 'ACCEPT', old, new, reason)); units.append((a, name)); ss.append((a, new, st[a], n['leaf']))
json.dump({'result': {'authored': heads}}, open(f'{D}/head/payload.json', 'w'))
open(f'{D}/RESULTS.tsv', 'w').write('address\tverdict\told\tnew\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
open(f'{D}/UNITS.tsv', 'w').write('address\tunit\n' + ''.join('\t'.join(r) + '\n' for r in units))
open(f'{D}/SELF_SYMBOLS.tsv', 'w').write('address\tsymbol\tstatus\tleaf_given\n' + ''.join('\t'.join(r) + '\n' for r in ss))
print(D, len(res))
