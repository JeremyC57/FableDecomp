#!/usr/bin/env python3
"""mkrow.py <outdir> <addr...>: per landed row, a HEAD payload (recheck.py: catalog source, test, flags, pass pattern, oracle cut from
FABLE_EXE: scratch only) in <outdir>/head/<a>/ and, when <W>/rows/<a>.cpp exists, a NEW payload in <outdir>/new/<a>/ with that source
(and <W>/rows/<a>_test.cpp if present) and the new `// Leaf:`. Run from the repo root with python3 -I, lane env sourced."""
import sys, os, json, re, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out = sys.argv[1]; addrs = sys.argv[2:]
tmp = out + '/_rc'; os.makedirs(tmp, exist_ok=True)
r = subprocess.run([sys.executable, '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/recheck.py', tmp] + addrs, capture_output=True, text=True)
open(tmp + '/recheck.out', 'w').write(r.stdout + r.stderr)
pay = json.load(open(tmp + '/payload.json')); orc = open(tmp + '/oracle.tsv').read().splitlines()
hdr, rows = orc[0], {l.split('\t')[0]: l for l in orc[1:]}
for e in pay['result']['authored']:
    a = e['address']
    for kind in ('head', 'new'):
        e2 = dict(e)
        if kind == 'new':
            p = f'{W}/rows/{a}.cpp'
            if not os.path.exists(p): continue
            e2['source_cpp'] = open(p, encoding='utf-8').read()
            t = f'{W}/rows/{a}_test.cpp'
            if os.path.exists(t): e2['test_cpp'] = open(t, encoding='utf-8').read()
            m = re.search(r'^//\s*Leaf:\s*(\S+)', e2['source_cpp'], re.M)
            if m: e2['leaf'] = m.group(1)
        d = f'{out}/{kind}/{a}'; os.makedirs(d, exist_ok=True)
        json.dump({'result': {'authored': [e2]}}, open(d + '/payload.json', 'w'))
        open(d + '/oracle.tsv', 'w').write(hdr + '\n' + rows[a] + '\n')
        print(kind, a, e2['leaf'], e2.get('flags', []), repr(e2['pass_pattern']))
