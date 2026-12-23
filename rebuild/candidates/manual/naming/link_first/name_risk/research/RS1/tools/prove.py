"""prove.py [address ...]: every row an edit changes, through the lane's cl (one at a time), from out/<addr>.cpp. For each row
  code     the row's own function against Fable.exe at its address, address fields masked, every field's target by name: the retail target of a relative
           field or the retail address in an absolute field must be an address the new name is bound to (reloc_bindings, self names, or the name the
           unedited row had there, which the landing has proven)
  tables   every class table of the row that TABLES.tsv lists, slot by slot against retail (as cl wrote it, not clang)
  copies   function copies the edit adds or changes: equal to retail at the address of the name, differs, or no address known
Result in work/prove.pkl; proven.py writes PROVEN.tsv from it. RESUME=1 goes on where it stopped; LIMIT=<seconds>."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import *
from want import SELF, pe
sys.path.insert(0, W + '/tools/decomp_pipeline')
AT = collections.defaultdict(set)
for l in open(W + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and re.fullmatch('[0-9a-f]{8}', q[1]): AT[q[0]].add(int(q[1], 16))
for a, n in SELF.items(): AT[n].add(a)
for a, n in FIX.items(): AT[n].add(int(a, 16))
PER = re.compile(r'\$|__real@|\?\?_C@|__ehhandler|__unwind|_\$')
u32 = lambda b, i: int.from_bytes(b[i:i+4], 'little')
def rdva(va, n):
    out = b''
    for i in range(0, n + 3, 4): out += pe.u32(va + i).to_bytes(4, 'little')
    return out[:n]
def funcs(ob):
    r = {}
    for nm, sec, val, scl, *x in ob.syms.values():
        if sec > 0 and x and x[0] and scl in (2, 3) and (nm.startswith('?') or nm.startswith('_') or nm.startswith('@')): r.setdefault(nm, (sec, val))
    return r
def body(ob, sv):
    sec, val = sv; d = ob.data(sec); ends = sorted(v for s, v in ((x[1], x[2]) for x in ob.syms.values() if x[4]) if s == sec and v > val); e = ends[0] if ends else len(d)
    return d[val:e], [(r[0] - val, ob.syms[r[1]][0], r[2]) for r in ob.relocs(sec) if val <= r[0] < e]
def against(a, b, rl, old=None):
    """'' when the bytes b with relocations rl are retail's at a, else what differs"""
    ret = rdva(a, len(b)); m = bytearray(b); q = bytearray(ret)
    for off, _, _ in rl:
        for k in range(off, min(off + 4, len(b))): m[k] = q[k] = 0
    while m and m[-1] in (0xCC, 0x90) and m[-1] != q[len(m) - 1]: m.pop(); q = q[:len(m)]
    if m != q: k = next(i for i in range(len(m)) if m[i] != q[i]); return 'bytes differ at +0x%x of 0x%x' % (k, len(m))
    bad = []
    for i, (off, n, ty) in enumerate(rl):
        if PER.search(n): continue
        tgt = (a + off + 4 + u32(ret, off)) & 0xffffffff if ty == 0x14 else u32(ret, off); add = u32(b, off)
        ok = {(x + add) & 0xffffffff for x in AT.get(n, ())} | {x + add for x in AT.get(L.blank(n), ())}
        if tgt in ok: continue
        if old and i < len(old) and old[i][0] == off and L.blank(old[i][1]) == L.blank(n): continue
        bad.append('%s at +0x%x: retail target %08x, name bound at %s' % (n, off, tgt, ','.join('%08x' % x for x in sorted(ok)[:3]) or 'nothing'))
    return '; '.join(bad)
def prove(o, V, env):
    fl = flags[o].split(); out = f'{ME}/work/cl/{o}.obj'
    if os.path.exists(out): os.remove(out)
    V.use_toolset(TOOLSET.get(o, '')); base = V.BASE_FLAGS + [f for f in fl if f not in V.BASE_FLAGS and f != '/D_USE_ANSI_CPP']
    r = V.cl(['/nologo', '/c'] + base + V.row_defines(base) + (['/IZ:' + x.replace('/', '\\') for x in (HD, os.path.dirname(src(o)))] if not TREE else []) + [f'/Fo{out}', SRC % o if not TREE else TREE + '/' + os.path.relpath(src(o), W)], env)
    if r.returncode or not os.path.exists(out): return {'compiled': 'no', 'why': re.sub(r'\s+', ' ', ' '.join(l for l in (r.stdout + r.stderr).splitlines() if 'error' in l))[:300] or 'rc %d' % r.returncode}
    new = L.Obj(open(out, 'rb').read()); of = f'{LP}/obj/{o}.obj'; old = L.Obj(open(of if os.path.exists(of) else out, 'rb').read()); a = int(o, 16); me = SELF.get(a); res = {'compiled': 'yes'}
    fn, fo = funcs(new), funcs(old); pick = lambda f, n: next((f[x] for x in f if x == n), None) or next((f[x] for x in f if L.blank(x) == L.blank(n)), None)
    fx = FIX.get(o); sn = (pick(fn, me) or fx and pick(fn, fx)) if me else None; so = pick(fo, me) if me else None
    if not sn: res['code'] = 'own function %s not in the object' % me
    else:
        b, rl = body(new, sn); ob = body(old, so) if so else (b'', []); d = against(a, b, rl, ob[1])
        if not d and so and len(ob[0]) != len(b): d = 'length %d, before the edit %d' % (len(b), len(ob[0]))
        res['code'] = d or 'equal'
        if d and so: res['before'] = against(a, *ob, ob[1]) or 'equal'
    T = tables(o, new); T0 = tables(o, old); res['tables'] = []
    for t, ra, _ in BADS.get(o, []):
        if t not in T: res['tables'].append((t, 'not emitted', '', [])); continue
        w = verdict(t, T[t], ra); w0 = verdict(t, T0[t], ra) if t in T0 else []; i1 = {x[0] for x in w}; i0 = {x[0] for x in w0}
        res['tables'].append((t, 'right' if not w else 'unchanged' if T[t] == T0.get(t) else 'improved' if len(i1) < len(i0) and not [x for x in i1 - i0 if x < len(want[t][ra]['slots'] if ra in want[t] else next(iter(want[t].values()))['slots'])] else 'wrong', str(w[:3]) if w else '', sorted(i1)))
    bt = {t for t, _, _ in BADS.get(o, [])}; res['newtables'] = [(t, None if t not in want else 'right' if not verdict(t, T[t]) else 'wrong') for t in T if t not in bt and T[t] != T0.get(t)]
    cp = []
    for n, sv in fn.items():
        if sv == sn or PER.search(n): continue
        b, rl = body(new, sv); x = pick(fo, n); ob = body(old, x) if x else None
        if ob and ob[0] == b and [(q[0], L.blank(q[1])) for q in ob[1]] == [(q[0], L.blank(q[1])) for q in rl]: continue
        if ob and ob[0] == b:   # same code, only names in it changed
            pass
        h = AT.get(n, set()); v = 'no address known' if not h else min((against(k, b, rl, ob[1] if ob else None) for k in h), key=len) or 'equal'
        if ob and v not in ('equal', 'no address known') and all(against(k, *ob, ob[1]) for k in h): v = 'differed before too'
        cp.append((n, 'changed' if ob else 'added', v))
    res['copies'] = cp; return res
TREE = os.environ.get('TREE', '')                                 # a checkout with the patches applied: compile the rows in place there, with its own headers
TOOLSET = {}; SRC = ME + '/out/%s.cpp'
ps = open(W + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) *= *'([^']*)'", blk))
    if kv.get('Compiler') and 'Address' in kv: TOOLSET[kv['Address'].lower()] = kv['Compiler']
BADS = pickle.load(open(ME + '/work/bads.pkl', 'rb'))
if __name__ == '__main__':
    import verify_and_land as V
    os.makedirs(HD + '/engine', exist_ok=True); [shutil.copy(f, HD + '/engine/') for f in glob.glob(ME + '/blocks/*.h')]
    env = V.env(); P = ME + '/work/prove.pkl'; os.makedirs(ME + '/work/cl', exist_ok=True)
    if os.environ.get('SRC'): SRC = os.environ['SRC']; P = os.environ['PKL']
    R = pickle.load(open(P, 'rb')) if os.path.exists(P) and (sys.argv[1:] or os.environ.get('RESUME')) else {}
    L_ = sys.argv[1:] or [f[:-4] for f in sorted(os.listdir(os.path.dirname(SRC))) if f.endswith('.cpp')]; t0 = time.time(); n = 0
    for o in L_:
        if o in R and os.environ.get('RESUME'): continue
        if time.time() - t0 > float(os.environ.get('LIMIT', 80)): print('stopped at', o); break
        R[o] = prove(o, V, env); n += 1
        if sys.argv[1:]: print(o, R[o])
        if n % 50 == 0: pickle.dump(R, open(P, 'wb'))
    pickle.dump(R, open(P, 'wb')); print(collections.Counter(('compiled' if v['compiled'] == 'yes' else 'cl error') + ', code ' + ('equal' if v.get('code') == 'equal' else 'not equal') for v in R.values()), len(R), '%.0fs' % (time.time() - t0))
