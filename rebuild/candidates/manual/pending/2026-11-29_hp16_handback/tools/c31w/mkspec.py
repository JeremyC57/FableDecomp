#!/usr/bin/env python3
"""mkspec.py <spec.json> rows=<a,a,...> units=<a,a,...>: tracker dry-run spec (trk_sandbox.py) for LAND candidate rows (work/pay + work/rc)
and units (work/units/<a>/new payload + relocation pairs of the HEAD / NEW unit objects). Run from the repo root, python3 -I -B, lane env."""
import sys, os, json, glob, contextlib, io
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentC31W'
out = sys.argv[1]; kv = dict(x.split('=', 1) for x in sys.argv[2:])
rows = [x for x in kv.get('rows', '').split(',') if x]; units = [x for x in kv.get('units', '').split(',') if x]
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
spec = dict(rows=[], units=[], descriptive=[])
for a in rows:
    e = json.load(open(f'{W}/work/pay/{a}/payload.json'))['result']['authored'][0]
    o = open(f'{W}/work/pay/{a}/oracle.tsv').read().splitlines()[1].split('\t')
    rc = json.load(open(f'{W}/work/rc/{a}.json'))
    spec['rows'].append(dict(addr=a, module=e['module'], name=e['name'], base=V.make_base(e['module'], e['name'].rsplit('::', 1)[-1], a),
                             src=f'{W}/pkg/rows/{a}/{a}.cpp', test=f'{W}/pkg/rows/{a}/{a}_test.cpp', **{'pass': e['pass_pattern']},
                             catalog_name=o[1], length=int(o[2]), self_symbol=rc['graded_symbol'], relpairs=rc['relpairs']))
def pairs(obj, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(obj, leaf)
    retail = K.rd(int(a, 16), n)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, obj, gsym, a, retail, built=built)
    return gsym, sorted({(s, '%08x' % t) for _, _, s, t in pr})
for a in units:
    res = {}
    for k in ('head', 'new'):
        e = json.load(open(f'{W}/work/units/{a}/{k}/payload.json'))['result']['authored'][0]
        n = int(open(f'{W}/work/units/{a}/{k}/oracle.tsv').read().splitlines()[1].split('\t')[2])
        obj = glob.glob(f'{W}/work/units/{a}/wd_{k}/*/*/{a}/{a}.obj')[0]
        res[k] = pairs(obj, e['leaf'], a, n)
    spec['units'].append(dict(addr=a, src=json.load(open(f'{W}/work/units/{a}/new/payload.json'))['result']['authored'][0]['source_cpp_path']
                              if False else f'{W}/work/units/{a}/new_src.cpp', head_symbol=res['head'][0], new_symbol=res['new'][0],
                              relpairs_old=res['head'][1], relpairs_new=res['new'][1]))
    open(f'{W}/work/units/{a}/new_src.cpp', 'w', encoding='utf-8').write(json.load(open(f'{W}/work/units/{a}/new/payload.json'))['result']['authored'][0]['source_cpp'])
json.dump(spec, open(out, 'w'), indent=1)
print('rows', len(spec['rows']), 'units', len(spec['units']))
