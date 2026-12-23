"""patches.py: writes patches/ from pack.pkl: G00_headers.diff and <group>/<addr>.diff, each against the repo's own paths (git apply from the root)."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *; import pickle, shutil, tempfile
use, ns, inc, dep, grp, dropped, pol = pickle.load(open(ME + '/work/pack.pkl', 'rb'))
def diff(pairs):
    with tempfile.TemporaryDirectory(dir=ME + '/work') as d:
        for p, a, b in pairs:
            for k, t in (('a', a), ('b', b)):
                if t is None: continue
                os.makedirs(os.path.dirname(f'{d}/{k}/{p}'), exist_ok=True); open(f'{d}/{k}/{p}', 'wb').write(t)
            os.makedirs(d + '/a', exist_ok=True)
        r = subprocess.run(['git', 'diff', '--no-index', '--no-prefix', '--no-color', 'a', 'b'], cwd=d, capture_output=True).stdout
    return r
def main():
    out = ME + '/patches'; shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    hs = [(f'rebuild/include/engine/{os.path.basename(f)}', None, open(f, 'rb').read()) for f in sorted(glob.glob(ME + '/blocks/*.h'))]
    open(out + '/G00_headers.diff', 'wb').write(diff(hs)); B = {}
    order = ['RESLOT', 'ENGINE_RESLOT', 'PREDICATE', 'INSERT', 'INSERT_NAMED', 'FILL', 'ENGINE_FILL', 'ENGINE_INSERT_NAMED', 'HELD_B']; n = 1
    for g in order:
        l = [o for o in use if grp[o] == g]
        if g in ('RESLOT', 'ENGINE_RESLOT'): l = [o for o in l if not dep[o]] + [o for o in l if dep[o]]
        k = max(1, -(-len(l) // 80)); z = -(-len(l) // k)
        for i in range(k): B['G%02d_%s' % (n, g) + ('_%02d' % (i + 1) if k > 1 else '')] = l[i*z:(i+1)*z]
        n += 1
    for b, l in B.items():
        os.makedirs(f'{out}/{b}')
        for o in l:
            p = os.path.relpath(src(o), W); t = diff([(p, open(src(o), 'rb').read(), open(f'{ME}/out/{o}.cpp', 'rb').read())]); assert t, o
            open(f'{out}/{b}/{o}.diff', 'wb').write(t)
    pickle.dump(B, open(ME + '/work/batches.pkl', 'wb')); return B
if __name__ == '__main__': B = main(); print(len(B), {b: len(l) for b, l in B.items()})
