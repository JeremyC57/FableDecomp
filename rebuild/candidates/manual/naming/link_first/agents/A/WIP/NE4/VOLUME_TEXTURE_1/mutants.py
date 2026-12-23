"""mutants.py : each changed body must fail the row's behaviour test (objects of the mutants are built in a private copy of the tree, $L/eu/n)"""
import os, subprocess, sys, re
from pathlib import Path
W, L = os.environ['W'], os.environ['L']; N = L + '/eu/n'; sys.path.insert(0, W + '/tools/decomp_pipeline'); os.chdir(W); a = sys.argv; sys.argv = ['x']; import verify_and_land as V; sys.argv = a
U, C, H = ('rebuild/src/compiled/00/a6/CVolumeTexture_Uninitialise_00a68060.cpp', 'rebuild/src/compiled/00/a6/CVolumeTexture_CreateTexture_00a68250.cpp', 'rebuild/include/engine/CVolumeTexture.h')
T = {k: open(W + '/' + k).read() for k in (U, C, H)}; D = Path(L + '/vt/mut'); D.mkdir(exist_ok=True); e = V.env(); bad = 0
M = [('00a68060', U, x, y) for x, y in (('Release() == 1', 'Release() == 0'), ('Release() == 1', 'Release() >= 1'), ('PD3DVolumeTexture, 1.0f', 'PD3DVolumeTexture, 2.0f'), ('        ReleaseTexture();\n', ''),
     ('        PData = 0;\n', ''), ('        ByteLength = 0;\n', ''), ('        PD3DVolumeTexture = 0;\n', ''), ('    if (PD3DVolumeTexture) {', '    ReleaseTexture();\n    if (PD3DVolumeTexture) {'), ('        PD3DVolumeTexture->AddRef();\n', ''))]
M += [('00a68250', H, x, y) for x, y in (('size.X, size.Y, size.Z, no_levels, usage', 'size.Y, size.X, size.Z, no_levels, usage'), ('no_levels, usage, format.GetAsD3DPixelFormat()', 'usage, no_levels, format.GetAsD3DPixelFormat()'), ('&PD3DVolumeTexture) >= 0', '&PD3DVolumeTexture) == 0'),
     ('&PD3DVolumeTexture) >= 0', '&PD3DVolumeTexture) < 0'), ('(D3DPOOL)pool', '(D3DPOOL)0'))]
for k in T: open(N + '/' + k, 'w').write(T[k])
for i, (ad, f, x, y) in enumerate([('00a68060', U, '', ''), ('00a68250', H, '', '')] + M):
    t = T[f]
    if x: assert t.count(x) == 1, (x, t.count(x)); t = t.replace(x, y)
    open(N + '/' + f, 'w').write(t); o = D / ('%d.obj' % i); o.unlink(missing_ok=True); src = N + '/' + (U if ad == '00a68060' else C)
    q = subprocess.run([sys.executable, '-I', W + '/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', src, str(o)], cwd=N, env=dict(os.environ, FABLE_ROOT=N, FABLE_REPO=N, W=N), capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=100)
    open(N + '/' + f, 'w').write(T[f])
    r = V.behaviour_of(open([p for p in Path('rebuild/tests/00/a6').glob('*_%s_test.cpp' % ad)][0]).read(), ad, ad + '_TEST PASS', D, e, o) if o.exists() else 'NO OBJECT ' + q.stdout[-200:]
    good = r == ('FAIL' if x else 'PASS'); bad += not good; print('ok ' if good else 'BAD', ad, repr(x[:50]), '->', repr(y[:50]), r, flush=True)
print(bad, 'wrong')
