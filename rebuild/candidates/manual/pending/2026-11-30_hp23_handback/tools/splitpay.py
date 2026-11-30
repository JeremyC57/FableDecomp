#!/usr/bin/env python3
"""splitpay.py <recheck dir> <out dir> [<newsrc dir>]: split a recheck.py payload.json / oracle.tsv into one dir per row
(<out>/<addr>/payload.json + oracle.tsv, the layout grade.sh reads). With <newsrc dir>, each row whose <newsrc>/<addr>.cpp exists takes
that text as source_cpp (and <newsrc>/<addr>_test.cpp as test_cpp when present); rows without one are skipped. The oracle holds retail
bytes: keep it under work/, never in a hand-back file. Prints the rows written."""
import sys, json, os
rc, out = sys.argv[1], sys.argv[2]; nd = sys.argv[3] if len(sys.argv) > 3 else None
P = json.load(open(f'{rc}/payload.json'))['result']['authored']
L = open(f'{rc}/oracle.tsv').read().split('\n'); hdr = L[0]; orc = {l.split('\t')[0].lower(): l for l in L[1:] if l}
n = 0
for e in P:
    a = e['address'].lower(); e = dict(e)
    if nd:
        p = f'{nd}/{a}.cpp'
        if not os.path.exists(p): continue
        e['source_cpp'] = open(p, encoding='utf-8', newline='').read()
        t = f'{nd}/{a}_test.cpp'
        if os.path.exists(t): e['test_cpp'] = open(t, encoding='utf-8', newline='').read()
    os.makedirs(f'{out}/{a}', exist_ok=True)
    json.dump({'result': {'authored': [e]}}, open(f'{out}/{a}/payload.json', 'w'))
    open(f'{out}/{a}/oracle.tsv', 'w').write(hdr + '\n' + orc[a] + '\n'); n += 1
print(out, n)
