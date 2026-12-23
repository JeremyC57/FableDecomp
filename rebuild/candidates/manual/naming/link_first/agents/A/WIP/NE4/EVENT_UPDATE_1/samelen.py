"""samelen.py TREE_H TREE_N OUT < file list : compile each file in two trees whose paths have the same length, then compare the whole objects except .debug$S;
the only thing evened out is TREE_N's own path text, which must become TREE_H's (same length, so no offset moves)."""
import os, re, sys, subprocess
sys.path.insert(0, os.environ['W'] + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
H, N, O = sys.argv[1:4]; assert len(H) == len(N) and H != N; os.makedirs(O, exist_ok=True)
def cc(t, f, k):
    p = t + '/' + f; o = '%s/%s.%s.obj' % (O, os.path.basename(f)[:-4], k); fl = []
    if not '/tests/' in f:
        for l in open(p, encoding='utf-8', errors='replace'):
            if l.startswith('// Flags: '): fl = l[10:].split(); break
    if os.path.exists(o): os.remove(o)
    q = subprocess.run([sys.executable, '-I', os.environ['W'] + '/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', p, o] + fl, cwd=t, env=dict(os.environ, FABLE_ROOT=t, FABLE_REPO=t, W=t), capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=100)
    return o if q.returncode == 0 and os.path.exists(o) else None
# a string constant's symbol is ??_C@_<len>@<hash>@<first letters>: the hash covers the path of a __FILE__ string, so it is dropped for strings that begin with Z:\\tmp (their text is compared as section data)
STR = lambda s: re.sub(r'^(\?\?_C@_\w+@)[A-P]+@(Z\?3\?2tmp\?2.*)$', r'\1*@\2', s)
def view(o, a, b):
    s, y = coff(o); d = {i + 1 for i, x in enumerate(s) if x['name'] == '.debug$S'}; hits = 0; out = []
    for i, x in enumerate(s):
        if i + 1 in d: continue
        r = bytes(x['raw'])
        for u, v in ((a, b), (a.replace('/', '\\'), b.replace('/', '\\'))): hits += r.count(u.encode()); r = r.replace(u.encode(), v.encode())
        out.append((i, x['name'], x['ch'], r, [(q, t, STR(y[k]['name']), y[k]['sec'], y[k]['value']) for q, k, t in x['rel']]))
    return (out, [(STR(v['name']), v['sec'], v['value'], v['cls']) for _, v in sorted(y.items()) if v['sec'] not in d]), hits
# the compiler sees the real path behind the scratch link as well: even out from the last folder that differs
tail = lambda t: '/'.join(t.split('/')[-2:]) + '/'
for f in sys.stdin.read().split():
    a, b = cc(H, f, 'h'), cc(N, f, 'n')
    if not a or not b: print('NO OBJECT', f); continue
    (va, _), (vb, k) = view(a, tail(H), tail(H)), view(b, tail(N), tail(H))
    print('SAME' if va == vb else 'DIFFERS', 'path texts %d' % k, f)
    if va != vb:
        for x, z in zip(va[0], vb[0]):
            if x != z: print('   section', x[1], len(x[3]), len(z[3]), [(p[2][:70], q[2][:70]) for p, q in zip(x[4], z[4]) if p != q][:3])
        print('   symbols', sorted({n[0][:90] for n in va[1]} ^ {n[0][:90] for n in vb[1]})[:6])
