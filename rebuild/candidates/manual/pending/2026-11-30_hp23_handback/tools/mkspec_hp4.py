#!/usr/bin/env python3
"""mkspec_hp4.py <spec.json>: tracker spec (trk_sandbox.py) for the HP4 units: per changed landed row, relocation pairs from its HEAD
object and its NEW object (strict grades), the unit source from the new payload, plus the DESCRIPTIVE.tsv lines. Repo root, python3 -I -B,
lane env sourced."""
import sys, os, json, glob, contextlib, io
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
w = W + '/work'
# addr: (head paydir, head grade dir, new paydir, new grade dir)
ROWS = {'0042d9e0': ('i2/pay', 'i2/gH', 'i2/pay', 'i2/gN'), '006e7a60': ('i2/pay', 'i2/gH', 'i2/pay', 'i2/gN'),
        '006e70a0': ('i2/pay', 'i2/gH', 'i2/pay', 'i2/gN2'), '004ab170': ('i2/pay', 'i2/gH', 'i2/pay', 'i2/gN3'),
        '00a67480': ('i3/payd', 'i3/gD', 'i3/payd', 'i3/gDN'),
        '004fe2a0': ('i5/pay', 'i5/gH', 'i5/pay', 'i5/gN'), '00507c30': ('i5/pay', 'i5/gH', 'i5/pay', 'i5/gN')}
for a in '00a67410 00a677d0 00a67860 00a67950 00a67a20'.split(): ROWS[a] = ('i3/pay', 'i3/gH', 'i3/pay', 'i3/gN')
os.makedirs(w + '/spec_src', exist_ok=True)
def pairs(obj, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(obj, leaf)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, obj, gsym, a, K.rd(int(a, 16), n), built=built)
    return gsym, sorted({(s, '%08x' % t) for _, _, s, t in pr})
spec = dict(rows=[], units=[], descriptive=[])
for l in open(W + '/DESCRIPTIVE.tsv').read().splitlines()[1:]:
    q = l.split('\t'); spec['descriptive'].append([q[0], q[1], q[2]])
for a, (hp, hg, np_, ng) in ROWS.items():
    res = {}
    for k, pd, gd in (('head', f'{hp}/head', hg), ('new', f'{np_}/new', ng)):
        e = json.load(open(f'{w}/{pd}/{a}/payload.json'))['result']['authored'][0]
        n = int(open(f'{w}/{pd}/{a}/oracle.tsv').read().splitlines()[1].split('\t')[2])
        obj = glob.glob(f'{w}/{gd}/{a}/wd/*/*/{a}/{a}.obj')[0]
        res[k] = pairs(obj, e['leaf'], a, n)
        if k == 'new':
            s = f'{w}/spec_src/{a}.cpp'; open(s, 'w', encoding='utf-8').write(e['source_cpp'])
    spec['units'].append(dict(addr=a, src=s, head_symbol=res['head'][0], new_symbol=res['new'][0],
                              relpairs_old=res['head'][1], relpairs_new=res['new'][1]))
json.dump(spec, open(sys.argv[1], 'w'), indent=1)
for u in spec['units']:
    print(u['addr'], u['head_symbol'], '->', u['new_symbol'], 'pairs_same' if u['relpairs_old'] == u['relpairs_new'] else 'pairs_changed',
          sorted(set(map(tuple, u['relpairs_new'])) ^ set(map(tuple, u['relpairs_old']))))
