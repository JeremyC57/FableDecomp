#!/usr/bin/env python3
"""mkunit7.py <unit dir> <reason> <newsrc dir> <head pay dir> <head grade dir> <new grade dir> <addr>[=unitname] ...: a land_scripted run
dir (rows/, tests/, orig/, head/payload.json, RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv, rows.txt) for HP7's units.
rows/<a>.cpp = <newsrc>/<a>.cpp; tests/<a>_test.cpp = the landed test (unchanged); orig/ = the landed source and test (HEAD, for diff and
restore); head/payload.json = the HEAD recheck payload entries (source_cpp checked equal to the repo file: a stale HEAD aborts).
RESULTS old / new = the graded symbol of the HEAD / new land-grade object (new leaf = the row's `// Leaf:` line, else the HEAD leaf);
SELF_SYMBOLS status = the new land grade. No bytes are written. Repo root, lane env, python3 -I -B."""
import sys, os, json, shutil, glob, contextlib, io, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
V = K.V
D, reason, nsrc, hpay, gh, gn = sys.argv[1:7]; args = sys.argv[7:]
sys.path.insert(0, 'tools/decomp_pipeline'); a0 = sys.argv; sys.argv = ['x']
import naming_status as ns
sys.argv = a0; ent = ns.landed_rows()
for s in ('rows', 'tests', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
def gsym(gd, a, leaf):
    ob = glob.glob(f'{gd}/{a}/wd/*/*/{a}/{a}.obj')[0]
    with contextlib.redirect_stderr(io.StringIO()): return V.obj_text(ob, leaf)[2]
heads, res, units, ss, rows = [], [], [], [], []
for arg in args:
    a, un = (arg.split('=', 1) + [os.path.basename(D)])[:2]
    e = ent[a]; src = 'rebuild/src/compiled/' + e['Source']; tst = 'rebuild/tests/' + e['TestSource'] if e.get('TestSource') else None
    shutil.copy(f'{nsrc}/{a}.cpp', f'{D}/rows/{a}.cpp'); shutil.copy(src, f'{D}/orig/{a}.cpp')
    if tst: shutil.copy(tst, f'{D}/tests/{a}_test.cpp'); shutil.copy(tst, f'{D}/orig/{a}_test.cpp')
    h = json.load(open(f'{hpay}/{a}/payload.json'))['result']['authored'][0]
    assert h['source_cpp'] == open(src, encoding='utf-8', newline='').read(), 'stale HEAD ' + a
    heads.append(h)
    m = re.search(r'^//\s*Leaf:\s*(\S+)', open(f'{nsrc}/{a}.cpp', encoding='utf-8').read(), re.M); nleaf = m.group(1) if m else h['leaf']
    st = next(l.split() for l in open(f'{gn}/done.txt') if l.split() and l.split()[0] == a)[3]
    old, new = gsym(gh, a, h['leaf']), gsym(gn, a, nleaf)
    res.append((a, 'ACCEPT', old, new, reason)); units.append((a, un)); ss.append((a, new, st, new)); rows.append(a)
json.dump({'result': {'authored': heads}}, open(f'{D}/head/payload.json', 'w'))
open(f'{D}/RESULTS.tsv', 'w').write('address\tverdict\told\tnew\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
open(f'{D}/UNITS.tsv', 'w').write('address\tunit\n' + ''.join('\t'.join(r) + '\n' for r in units))
open(f'{D}/SELF_SYMBOLS.tsv', 'w').write('address\tsymbol\tstatus\tleaf_given\n' + ''.join('\t'.join(r) + '\n' for r in ss))
open(f'{D}/rows.txt', 'w').write('\n'.join(rows) + '\n')
print(D, len(rows))
