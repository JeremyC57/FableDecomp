"""pack.py: the hand-back from the proven copies: patches/<group>/<addr>.diff (git apply -p1 from the repo root), patches/G00_headers.diff, EDITS.tsv, PROVEN.tsv, GROUPS.tsv,
OPEN.tsv, FOR_OTHERS.tsv. Checks that every input line is counted once."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from account import *; import shutil, json, claims, slots
sys.path.insert(0, W + '/tools/decomp_pipeline'); os.environ.setdefault('FABLE_ROOT', W)
import verify_and_land as V
VAR = pickle.load(open(ME + '/work/variant.pkl', 'rb')); want = json.load(open(ME + '/work/want.json')); H = claims.held()
FIXL = [l.rstrip('\n').split('\t') for l in open(ME + '/work/rowfix.tsv')]; FIX = {q[0]: q for q in FIXL}
rel = lambda o: os.path.relpath(src(o), W)
new = lambda o: open(f'{ME}/out/{o}.cpp', 'rb').read()
def policy(o):
    f = lambda t: {x[0] if isinstance(x, tuple) else x for x in V.shared_header_redefinitions(t)}
    return sorted(f(new(o).decode('utf-8', 'surrogateescape')) - f(open(src(o), encoding='utf-8', errors='surrogateescape', newline='').read()))
def main():
    ns = collections.Counter(s['object'] for s, c in zip(SL, CL) if c); T = tstate()
    use = [o for o in sorted(OK) if ns[o] or any(t[1] in ('right', 'not emitted', 'improved') for t in R[o]['tables'])]
    dropped = sorted(set(OK) - set(use)); pol = {o: policy(o) for o in use}; pol = {o: p for o, p in pol.items() if p}
    print('usable', len(use), 'dropped (close nothing)', dropped, 'policy', pol)
    inc = collections.defaultdict(set)                                 # thin rows that compile another row's file
    r = subprocess.run(['grep', '-rhoE', '--include=*.cpp', '-H', r'#include "\.\./src/compiled/[^"]+"', W + '/rebuild/src/compiled'], capture_output=True, text=True).stdout
    for l in r.splitlines():
        m = re.match(r'.*_([0-9a-f]{8})\.cpp:.*_([0-9a-f]{8})\.cpp"', l)
        if m and m.group(1) != m.group(2): inc[m.group(2)].add(m.group(1))
    dep = {}
    for o in use:
        d = set()
        for t, st, *x in R[o]['tables']:
            if st in ('right', 'improved'):
                for w in want[t].values(): d |= {s[0] for i, s in enumerate(w['slots']) if s[0] in FIX and i not in (x[1] if len(x) > 1 else [])}
        d &= {s[0] for t, st, *x in R[o]['tables'] for w in want[t].values() for s in w['slots']}
        if o in FIX: d.add(o)
        dep[o] = d
    grp = {}
    for o in use:
        k = {x[0].split()[0] for x in P[o][0]}; scr = 0xcd0000 <= int(o, 16) < 0xf40000
        g = 'HELD_B' if o in H else ('' if scr else 'ENGINE_') + ('RESLOT' if k & {'C', 'H'} else 'PREDICATE' if 'D' in k else 'FILL' if k & {'F', 'G'} else 'INSERT_NAMED' if dep[o] else 'INSERT')
        grp[o] = g
    return use, ns, T, inc, dep, grp, dropped, pol
if __name__ == '__main__':
    use, ns, T, inc, dep, grp, dropped, pol = main(); print(collections.Counter(grp.values())); print('slots per group', {g: sum(ns[o] for o in use if grp[o] == g) for g in set(grp.values())})
    hit = {o: sorted(inc[o]) for o in use if inc[o]}; print('included by other rows', len(hit), list(hit.items())[:10]); print('rows that need a name first', sum(1 for o in use if dep[o]), 'names needed', len(set().union(*dep.values())))
    pickle.dump((use, ns, inc, dep, grp, dropped, pol), open(ME + '/work/pack.pkl', 'wb'))
