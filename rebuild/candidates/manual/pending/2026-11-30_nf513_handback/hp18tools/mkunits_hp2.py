#!/usr/bin/env python3
"""mkunits_hp2.py: land_scripted run dirs for the HP2 units in UNITS/<unit>/ (rows/, tests/, orig/, head/payload.json, RESULTS.tsv,
UNITS.tsv, SELF_SYMBOLS.tsv; head/payload.json = recheck.py HEAD payloads, land_scripted's staleness input). Rows / tests from rows/<a>.cpp / rows/<a>_test.cpp; HEAD files from the repo catalog; graded symbol and status
from the strict new grade logs (work/g/<gdir>/<a>/vland.log) given in GRADES below. Repo root, python3 -I."""
import sys, os, json, shutil, re
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF513'
ent = ns.landed_rows()
U = json.load(open(W + '/work/units_spec.json'))   # {unit: {"rows": {addr: {"old","new","status","reason"}}}}
for unit, u in U.items():
    d = f'{W}/UNITS/{unit}'
    for sub in ('rows', 'tests', 'orig', 'head'): os.makedirs(f'{d}/{sub}', exist_ok=True)
    res = ['address\tverdict\told\tnew\treason']; uu = ['address\tunit']; ss = ['address\tsymbol\tstatus\tleaf_given']; head = []
    for a, r in u['rows'].items():
        e = ent[a]; src = 'rebuild/src/compiled/' + e['Source']; tst = 'rebuild/tests/' + e['TestSource'] if e.get('TestSource') else None
        shutil.copy(f'{W}/rows/{a}.cpp', f'{d}/rows/{a}.cpp'); shutil.copy(src, f'{d}/orig/{a}.cpp')
        if tst:
            shutil.copy(tst, f'{d}/orig/{a}_test.cpp')
            t = f'{W}/rows/{a}_test.cpp'
            shutil.copy(t if os.path.exists(t) else tst, f'{d}/tests/{a}_test.cpp')
        leaf = re.search(r'^//\s*Leaf:\s*(\S+)', open(f'{W}/rows/{a}.cpp').read(), re.M).group(1)
        res.append(f"{a}\tACCEPT\t{r['old']}\t{r['new']}\t{r['reason']}"); uu.append(f'{a}\t{unit}')
        ss.append(f"{a}\t{r['new']}\t{r['status']}\t{leaf}")
        h = json.load(open(f'{W}/work/pay/head/{a}/payload.json'))['result']['authored'][0]
        assert h['source_cpp'] == open(src, encoding='utf-8').read(), a   # HEAD payload = the landed source now
        head.append(h)
    open(f'{d}/RESULTS.tsv', 'w').write('\n'.join(res) + '\n'); open(f'{d}/UNITS.tsv', 'w').write('\n'.join(uu) + '\n')
    open(f'{d}/SELF_SYMBOLS.tsv', 'w').write('\n'.join(ss) + '\n')
    json.dump({'result': {'authored': head}}, open(f'{d}/head/payload.json', 'w'))
    print(unit, len(u['rows']))
