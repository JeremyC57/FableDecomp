#!/usr/bin/env python3
"""mkunitdir_hp24.py <unit name> <reason> <paydir> <evdir>; test "-" = unchanged <addr>=<src>,<test> ...: a land_scripted run dir UNITS/<name>/ (rows/, tests/, orig/, head/payload.json,
RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv) from work/units/<addr>/{head,new} and the HEAD / new objects' graded symbols (objcmp evidence).
orig/ holds the current landed source and test (HEAD), for diff and restore. No bytes are written."""
import sys, os, json, re, shutil
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25'
OWNER = dict(x.split(":") for x in os.environ.get("OWNERS", "").split() if ":" in x)   # HP23: OWNERS="binder:owner ..."
name, reason, PAY, EV = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]; D = f'{W}/UNITS/{name}'
for s in ('rows', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
heads, res, units, ss = [], [], [], []
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline'); argv0 = sys.argv; sys.argv = ['x']
import naming_status as ns
sys.argv = argv0; ent = ns.landed_rows()
for arg in sys.argv[5:]:
    a, f = arg.split('=', 1); src, tst = f.split(',')
    shutil.copy(src, f'{D}/rows/{a}.cpp')
    if tst != '-': os.makedirs(f'{D}/tests', exist_ok=True); shutil.copy(tst, f'{D}/tests/{a}_test.cpp')
    e = ent[a]; shutil.copy('/home/user/FableDecomp/rebuild/src/compiled/' + e['Source'], f'{D}/orig/{a}.cpp')
    if e.get('TestSource'): shutil.copy('/home/user/FableDecomp/rebuild/tests/' + e['TestSource'], f'{D}/orig/{a}_test.cpp')
    h = json.load(open(f'{PAY}/head/{a}/payload.json'))['result']['authored'][0]
    assert h['source_cpp'] == open('/home/user/FableDecomp/rebuild/src/compiled/' + e['Source'], encoding='utf-8').read(), 'stale ' + a
    heads.append(h)
    first = open(f'{EV}/objcmp_{a}.txt').readline().strip().split(' ', 2)
    if first[1] == 'True': old = new = first[2]
    else: old, new = first[2].split(' -> ')
    res.append((a, 'ACCEPT', old, new, reason)); units.append((a, OWNER.get(a, a), '-')); ss.append((a, new, 'RELOCATION_MATCH', new))   # RHP22-1: unit = the row's own address (a binder: its owner row's)
json.dump({'result': {'authored': heads}}, open(f'{D}/head/payload.json', 'w'))
open(f'{D}/RESULTS.tsv', 'w').write('address\tverdict\told\tnew\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
open(f'{D}/UNITS.tsv', 'w').write('address\tunit\tkind\n' + ''.join('\t'.join(r) + '\n' for r in units))
open(f'{D}/SELF_SYMBOLS.tsv', 'w').write('address\tsymbol\tstatus\tleaf_given\n' + ''.join('\t'.join(r) + '\n' for r in ss))
print(D, len(res))
