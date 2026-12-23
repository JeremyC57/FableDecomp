"""check.py [address ...]: every edited copy in out/ through clang (32-bit MSVC target) and each of its class tables against retail's slots
(work/want.json). Result per table: right / wrong (slot, got, wanted) / not emitted / file not parsed (= unchecked, never passed). Tables only."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vt import *; import json, pickle, shutil, time
want = json.load(open(ME + '/work/want.json')); HD = ME + '/work/inc'
FIX = {'%08x' % int(q[0], 16): q[2] for q in (l.rstrip('\n').split('\t') for l in open(ME + '/work/rowfix.tsv')) if len(q) > 2} if os.path.exists(ME + '/work/rowfix.tsv') else {}
def verdict(t, got, ra=''):
    best = None
    for w in ([want[t][ra]] if ra in want[t] else want[t].values()):
        bad = []
        for i in range(max(len(got), len(w['slots']))):
            g = got[i] if i < len(got) else None; q = w['slots'][i] if i < len(w['slots']) else None
            r = None if q is None else FIX.get(q[0]) or q[2] or q[1]
            if g is None or r is None or norm(g) != norm(r): bad.append((i, g, r))
        if best is None or len(bad) < len(best): best = bad
    return best
def run(o, text, B):
    r, e = clang(o, text, [HD])
    if r is None: return {t: ('unparsed', e) for t, _, _ in B}
    if any(t not in r for t, _, _ in B): r2, _ = clang(o, text, [HD], ['-femit-all-decls']); r = {**(r2 or {}), **r}
    return {t: (('not emitted', '') if t not in r else (lambda b: ('wrong', b) if b else ('right', ''))(verdict(t, r[t], ra))) for t, ra, _ in B}
if __name__ == '__main__':
    os.makedirs(HD + '/engine', exist_ok=True); [shutil.copy(f, HD + '/engine/') for f in glob.glob(ME + '/blocks/*.h')]
    B = pickle.load(open(ME + '/work/bads.pkl', 'rb')); P = ME + '/work/check.pkl'; R = {}
    L_ = sys.argv[1:] or [f[:-4] for f in sorted(os.listdir(ME + '/out')) if f.endswith('.cpp')]
    if sys.argv[1:] or os.environ.get('RESUME'): R = pickle.load(open(P, 'rb')) if os.path.exists(P) else {}
    t0 = time.time()
    for o in L_:
        if os.environ.get('RESUME') and o in R: continue
        if time.time() - t0 > 80: print('stopped at', o, '(set RESUME=1)'); break
        R[o] = run(o, open(f'{ME}/out/{o}.cpp', encoding='utf-8', errors='surrogateescape', newline='').read(), B[o])
    pickle.dump(R, open(P, 'wb')); print(collections.Counter(v[0] for x in R.values() for v in x.values()), 'files', len(R), '%.0fs' % (time.time() - t0))
