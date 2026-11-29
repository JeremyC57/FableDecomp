#!/usr/bin/env python3
"""census_cc.py <outdir> <addrs.txt> [--tests]: (HP14: --tests compiles each row's landed test instead) HP11 item 3 compile-only census. Each landed row's HEAD source compiled with VC7.1 (ccl.py: /O2 /Oy
/W3 + row defines) plus its catalog CompilerFlags beyond the base (RHP3-1: census copies in each row's own mode), FABLE_ROOT = the
environment's. One sequential job; per-row `timeout 900`. Writes <outdir>/<a>.obj and <outdir>/<a>.log. Repo root, lane env."""
import sys, os, subprocess
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv; sys.argv = ['x']; import naming_status as ns; sys.argv = argv
TESTS = '--tests' in sys.argv; sys.argv = [x for x in sys.argv if x != '--tests']
out, af = sys.argv[1:3]; os.makedirs(out, exist_ok=True); ent = ns.landed_rows()
T = os.path.dirname(os.path.abspath(__file__))
for a in open(af).read().split():
    e = ent[a]; fl = [f for f in (e.get('CompilerFlags') or '').split() if f not in ('/O2', '/Oy', '/W3')]
    r = subprocess.run(['timeout', '900', 'python3', '-I', '-B', T + '/ccl.py', ('rebuild/tests/' + e['TestSource'] if TESTS else 'rebuild/src/compiled/' + e['Source']), f'{out}/{a}.obj'] + fl,
                       capture_output=True, text=True)
    open(f'{out}/{a}.log', 'w').write(' '.join(fl) + '\n' + r.stdout[-3000:] + r.stderr[-2000:])
    print(a, 'rc0' if 'rc 0' in r.stdout else 'FAIL', ' '.join(fl), flush=True)
print('CENSUS_DONE', flush=True)
