#!/usr/bin/env python3
"""mkunits.py <outdir> <addr>=<unit src>[,<unit test>] ...: for each landed row, a HEAD payload (recheck.py's, from the catalog: CompilerFlags,
Leaf, PassPattern) in <outdir>/<a>/head/ and a NEW payload in <outdir>/<a>/new/ with the unit's source, the unit's test when given (else the
HEAD test), the unit's `// Leaf:` and the pass pattern of the test it runs. The oracle is the catalog row (needed by vland; scratch only).
Run from the repo root with python3 -I (calls lane_tools/recheck.py, which writes only <outdir>)."""
import sys, os, json, re, subprocess
out = sys.argv[1]
LT = 'tools/decomp_pipeline/linux_lane/lane_tools'
for arg in sys.argv[2:]:
    a, files = arg.split('=', 1); fl = files.split(',')
    h = f'{out}/{a}/head'; n = f'{out}/{a}/new'; os.makedirs(h, exist_ok=True); os.makedirs(n, exist_ok=True)
    r = subprocess.run(['python3', '-I', LT + '/recheck.py', h, a], capture_output=True, text=True)
    p = json.load(open(h + '/payload.json'))
    if not p['result']['authored']: print(a, 'NO_HEAD_PAYLOAD', r.stdout.strip()); continue
    e = dict(p['result']['authored'][0])
    src = open(fl[0], encoding='utf-8').read(); e['source_cpp'] = src
    m = re.search(r'^//\s*Leaf:\s*(\S+)', src, re.M)
    if m: e['leaf'] = m.group(1)
    if len(fl) > 1 and fl[1]:
        tst = open(fl[1], encoding='utf-8').read(); e['test_cpp'] = tst
        pats = re.findall(r'"([^"\n]*PASS)\\?n?"', tst)
        if pats and e['pass_pattern'] not in pats: e['pass_pattern'] = pats[-1]
    fm = re.search(r'^//\s*Flags:[ \t]*(.*)$', src, re.M)
    json.dump({'result': {'authored': [e]}}, open(n + '/payload.json', 'w'))
    open(n + '/oracle.tsv', 'w').write(open(h + '/oracle.tsv').read())
    print(a, 'head_leaf', p['result']['authored'][0].get('leaf'), 'new_leaf', e.get('leaf'), 'catalog_flags', e.get('flags'),
          'unit_flags_line', fm.group(1).strip() if fm else '-', 'test', 'unit' if len(fl) > 1 and fl[1] else 'HEAD', 'pass', e['pass_pattern'])
