#!/usr/bin/env python3
"""mkrun11.py <rundir> <unitprefix> <newsrcdir> <headpayload.json> <reason> <addr...>: HP11 land_scripted run dir. rows/<a>.cpp (new),
orig/<a>.cpp + orig/<a>_test.cpp (HEAD, each checked byte-equal to the landed file), head/payload.json from orig/ (RHP10-9), rows.txt,
UNITS.tsv (one unit per row: <prefix>_<a>), SELF_SYMBOLS.tsv (new Leaf), RESULTS.tsv (old self from self_symbols.tsv -> new). Tests are
unchanged (each test carries its own flat model; no tests/ copy). Repo root, python3 -I -B."""
import sys, os, re, json, csv, shutil
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv; sys.argv = ['x']; import naming_status as ns; sys.argv = argv
run, pre, nd, hp, why = sys.argv[1:6]; addrs = sys.argv[6:]
ent = ns.landed_rows()
ss = {}
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): ss[r['address'].lower()] = r['symbol']
H = {e['address']: e for e in json.load(open(hp))['result']['authored']}
for d in ('rows', 'orig', 'head'): os.makedirs(f'{run}/{d}', exist_ok=True)
auth = []; U = ['address\tunit']; SS = ['address\tsymbol\tstatus\tleaf_given']; RS = ['address\tverdict\told\tnew\treason']
for a in addrs:
    e = ent[a]; src = 'rebuild/src/compiled/' + e['Source']; tst = 'rebuild/tests/' + e['TestSource'] if e.get('TestSource') else None
    shutil.copy(f'{nd}/{a}.cpp', f'{run}/rows/{a}.cpp'); shutil.copy(src, f'{run}/orig/{a}.cpp')
    if tst: shutil.copy(tst, f'{run}/orig/{a}_test.cpp')
    assert open(f'{run}/orig/{a}.cpp', 'rb').read() == open(src, 'rb').read()
    h = dict(H[a]); assert h['source_cpp'] == open(src, encoding='utf-8').read(), a
    auth.append(h)
    new = re.search(r'^//\s*Leaf:\s*(\S+)', open(f'{nd}/{a}.cpp').read(), re.M).group(1)
    U.append(f'{a}\t{pre}_{a}'); SS.append(f'{a}\t{new}\tRELOCATION_MATCH\t{new}')
    RS.append(f'{a}\tACCEPT\t{ss.get(a, "-")}\t{new}\t{why}')
json.dump({'result': {'authored': auth}}, open(f'{run}/head/payload.json', 'w'))
open(f'{run}/rows.txt', 'w').write('\n'.join(addrs) + '\n')
for n, L in (('UNITS.tsv', U), ('SELF_SYMBOLS.tsv', SS), ('RESULTS.tsv', RS)): open(f'{run}/{n}', 'w').write('\n'.join(L) + '\n')
print(run, len(addrs))
