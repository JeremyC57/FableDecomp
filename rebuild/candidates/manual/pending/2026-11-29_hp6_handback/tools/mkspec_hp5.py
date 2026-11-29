#!/usr/bin/env python3
"""mkspec_hp5.py <spec.json> <group> [<group>...]: tracker spec (trk_sandbox.py) for HP5's units: per changed landed row, relocation
pairs from its HEAD object (non-strict grade) and its NEW object (strict grade), the unit source from the new payload. Groups:
cvolume (9 rows), csurface (3), cscriptthing (28). Repo root, python3 -I -B, lane env sourced."""
import sys, os, json, glob, contextlib, io
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
w = W + '/work'
G = {'cvolume': {a: ('u4', 'g/head0', 'u4', 'g/f_new_s') for a in '009fccf0 009fcd10 00a673e0 00a67420 00a67460 00a674b0 00a67730 00a67770 00a67da0'.split()},
     'csurface': {a: ('u2', 'g/head0', 'u2', 'g/new_s2') for a in '009f33e0 009f40a0 009f3b00'.split()},
     'cscriptthing': {a: ('u3', 'g/c_head0', 'u3', 'g/c_new_s') for a in open(w + '/cst22.txt').read().split()}}
ROWS = {}
for g in sys.argv[2:]: ROWS.update(G[g])
os.makedirs(w + '/spec_src', exist_ok=True)
def pairs(obj, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(obj, leaf)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, obj, gsym, a, K.rd(int(a, 16), n), built=built)
    return gsym, sorted({(s, '%08x' % t) for _, _, s, t in pr})
spec = dict(rows=[], units=[], descriptive=[])
for a, (hp, hg, np_, ng) in sorted(ROWS.items()):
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
