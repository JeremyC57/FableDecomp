#!/usr/bin/env python3
"""mkspec_hp6.py <spec.json> <paydir:g_head0:g_new0:addrs.txt> ...: tracker spec (trk_sandbox.py) for HP6's units: per changed row, the
relocation pairs of its HEAD object and its NEW object (non-strict grades), the graded symbols, the new source from the new payload.
Repo root, python3 -I -B, lane env sourced."""
import sys, os, json, glob, contextlib, io
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
os.makedirs(W + '/work/spec_src', exist_ok=True)
def pairs(obj, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(obj, leaf)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, obj, gsym, a, K.rd(int(a, 16), n), built=built)
    return gsym, sorted({(s, '%08x' % t) for _, _, s, t in pr})
spec = dict(rows=[], units=[], descriptive=[])
for grp in sys.argv[2:]:
    pay, gh, gn, af = grp.split(':')
    for a in open(af).read().split():
        res = {}
        for k, gd in (('head', gh), ('new', gn)):
            e = json.load(open(f'{pay}/{k}/{a}/payload.json'))['result']['authored'][0]
            n = int(open(f'{pay}/{k}/{a}/oracle.tsv').read().splitlines()[1].split('\t')[2])
            obj = glob.glob(f'{gd}/{a}/wd/*/*/{a}/{a}.obj')[0]
            res[k] = pairs(obj, e['leaf'], a, n)
            if k == 'new':
                s = f'{W}/work/spec_src/{a}.cpp'; open(s, 'w', encoding='utf-8').write(e['source_cpp'])
        spec['units'].append(dict(addr=a, src=s, head_symbol=res['head'][0], new_symbol=res['new'][0],
                                  relpairs_old=res['head'][1], relpairs_new=res['new'][1]))
json.dump(spec, open(sys.argv[1], 'w'), indent=1)
for u in spec['units']:
    print(u['addr'], u['head_symbol'], '->', u['new_symbol'], 'pairs_same' if u['relpairs_old'] == u['relpairs_new'] else 'pairs_changed')
