"""splitpay2.py <payload.json> <oracle.tsv> <outdir> <newsrcdir|-> <addr...>: one payload dir per row (<outdir>/<a>/payload.json + oracle.tsv);
with <newsrcdir>, source_cpp := <newsrcdir>/<a>.cpp and leaf := its `// Leaf:` symbol (a test replaced only where <newsrcdir>/<a>_test.cpp exists). HP11."""
import sys, json, os, re
pay, orc, out, nd = sys.argv[1:5]; want = sys.argv[5:]
d = json.load(open(pay)); O = {l.split('\t')[0].lower(): l for l in open(orc).read().splitlines()[1:]}
hdr = open(orc).read().splitlines()[0]
for e in d['result']['authored']:
    a = e['address']
    if a not in want: continue
    e = dict(e)
    if nd != '-':
        t = open(f'{nd}/{a}.cpp').read(); e['source_cpp'] = t
        m = re.search(r'^//\s*Leaf:\s*(\S+)', t, re.M); e['leaf'] = m.group(1)
        if os.path.exists(f'{nd}/{a}_test.cpp'): e['test_cpp'] = open(f'{nd}/{a}_test.cpp').read()   # a changed test
    os.makedirs(f'{out}/{a}', exist_ok=True)
    json.dump({'result': {'authored': [e]}}, open(f'{out}/{a}/payload.json', 'w'))
    open(f'{out}/{a}/oracle.tsv', 'w').write(hdr + '\n' + O[a] + '\n')
