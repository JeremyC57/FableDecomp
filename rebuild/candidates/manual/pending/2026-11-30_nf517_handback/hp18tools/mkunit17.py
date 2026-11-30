#!/usr/bin/env python3
"""mkunit17.py <unit> <paydir:addr=src:self:status> ... --reason=TEXT: a land_scripted run dir UNITS/<unit>/: rows.txt, rows/<a>.cpp (new),
orig/<a>.cpp + orig/<a>_test.cpp (the landed HEAD files, checked equal to the HEAD payload), head/payload.json (the HEAD payloads'
authored entries, merged), SELF_SYMBOLS.tsv, RESULTS.tsv, UNITS.tsv, and an empty TABLE_CHANGES.tsv header when none exists. No bytes."""
import sys, os, json, shutil
A = os.environ['A']; R = '/home/user/FableDecomp'
args = [x for x in sys.argv[1:] if not x.startswith('--')]; reason = [x[9:] for x in sys.argv[1:] if x.startswith('--reason=')][0]
name = args[0]; D = f'{A}/UNITS/{name}'
for s in ('rows', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
sys.path.insert(0, R + '/tools/decomp_pipeline'); argv0 = sys.argv; sys.argv = ['x']; import naming_status as ns; sys.argv = argv0
ent = ns.landed_rows(); auth = []; rows = []; ss = ['address\tsymbol\tstatus\tleaf_given']; res = ['address\tverdict\told\tnew\treason']
un = ['address\tunit']
for spec in args[1:]:
    pay, rest = spec.split(':', 1); a, rest = rest.split('=', 1); src, self_, st, old = rest.split(':')
    e = ent[a]; srcp = R + '/rebuild/src/compiled/' + e['Source']
    h = json.load(open(f'{pay}/head/{a}/payload.json'))['result']['authored'][0]
    assert h['source_cpp'] == open(srcp, encoding='utf-8').read(), 'stale ' + a
    shutil.copy(srcp, f'{D}/orig/{a}.cpp')
    if e.get('TestSource'):
        tp = R + '/rebuild/tests/' + e['TestSource']; shutil.copy(tp, f'{D}/orig/{a}_test.cpp')
        assert h.get('test_cpp', '') == open(tp, encoding='utf-8').read(), 'stale test ' + a
    shutil.copy(src, f'{D}/rows/{a}.cpp'); auth.append(h); rows.append(a)
    ss.append(f'{a}\t{self_}\t{st}\t{self_}'); res.append(f'{a}\tACCEPT\t{old}\t{self_}\t{reason}'); un.append(f'{a}\t{name}')
json.dump({'result': {'authored': auth}}, open(f'{D}/head/payload.json', 'w'), indent=1)
open(f'{D}/rows.txt', 'w').write('\n'.join(rows) + '\n')
for f, l in (('SELF_SYMBOLS.tsv', ss), ('RESULTS.tsv', res), ('UNITS.tsv', un)): open(f'{D}/{f}', 'w').write('\n'.join(l) + '\n')
if not os.path.exists(f'{D}/TABLE_CHANGES.tsv'): open(f'{D}/TABLE_CHANGES.tsv', 'w').write('action\tsymbol\ttarget\twitness\tnote\n')
print('UNIT', name, rows)
