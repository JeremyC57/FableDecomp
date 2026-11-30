#!/usr/bin/env python3
"""mkspec_hp1.py <spec.json> rows=<a,...> units=<a,...> [rowpay=codex] [unitpay=new] [unitg=new]: tracker spec (trk_sandbox.py) for HP1.
Rows: work/pay/<rowpay>/<a> payload + work/g/<rowpay> rowcheck json (evidence/rowcheck_codex). Units: ported landed rows, relocation pairs from the
HEAD (work/g/head0) and NEW (work/g/<unitg>) objects; the unit source is the payload's source_cpp written to work/spec_src. Repo root, -I -B."""
import sys, os, json, glob, contextlib, io
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF517'
out = sys.argv[1]; kv = dict(x.split('=', 1) for x in sys.argv[2:])
rows = [x for x in kv.get('rows', '').split(',') if x]; units = [x for x in kv.get('units', '').split(',') if x]
rp, up, ug = kv.get('rowpay', 'codex'), kv.get('unitpay', 'new'), kv.get('unitg', 'new')
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
os.makedirs(W + '/work/spec_src', exist_ok=True)
spec = dict(rows=[], units=[], descriptive=[])
for a in rows:
    e = json.load(open(f'{W}/work/pay/{rp}/{a}/payload.json'))['result']['authored'][0]
    o = open(f'{W}/work/pay/{rp}/{a}/oracle.tsv').read().splitlines()[1].split('\t')
    rc = json.load(open(f'{W}/evidence/rowcheck_codex/{a}_{rp}.json'))
    s, t = f'{W}/work/spec_src/{a}.cpp', f'{W}/work/spec_src/{a}_test.cpp'
    open(s, 'w', encoding='utf-8').write(e['source_cpp']); open(t, 'w', encoding='utf-8').write(e.get('test_cpp') or '')
    spec['rows'].append(dict(addr=a, module=e['module'], name=e['name'], base=V.make_base(e['module'], e['name'].rsplit('::', 1)[-1], a),
                             src=s, test=t, **{'pass': e['pass_pattern']}, catalog_name=o[1], length=int(o[2]),
                             self_symbol=rc['graded_symbol'], relpairs=rc['relpairs']))
def pairs(obj, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(obj, leaf)
    retail = K.rd(int(a, 16), n)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, obj, gsym, a, retail, built=built)
    return gsym, sorted({(s, '%08x' % t) for _, _, s, t in pr})
for a in units:
    res = {}
    for k, pk, gk in (('head', 'head', 'head0'), ('new', up, ug)):
        e = json.load(open(f'{W}/work/pay/{pk}/{a}/payload.json'))['result']['authored'][0]
        n = int(open(f'{W}/work/pay/{pk}/{a}/oracle.tsv').read().splitlines()[1].split('\t')[2])
        obj = glob.glob(f'{W}/work/g/{gk}/{a}/wd/*/*/{a}/{a}.obj')[0]
        res[k] = pairs(obj, e['leaf'], a, n)
        if k == 'new':
            s = f'{W}/work/spec_src/{a}.cpp'; open(s, 'w', encoding='utf-8').write(e['source_cpp'])
    spec['units'].append(dict(addr=a, src=s, head_symbol=res['head'][0], new_symbol=res['new'][0],
                              relpairs_old=res['head'][1], relpairs_new=res['new'][1]))
json.dump(spec, open(out, 'w'), indent=1)
print('rows', len(spec['rows']), 'units', len(spec['units']), [(u['addr'], u['head_symbol'] == u['new_symbol'], u['relpairs_old'] == u['relpairs_new']) for u in spec['units']])
