#!/usr/bin/env python3
"""orphan_warm.py OBJDIR compare|fill [workers] [minutes]: fill orphan_check.py's symbol cache from objects that a snapshot build of the tree in the
current directory already compiled (link_first/probe/build_objs.py), so that the gate does not compile the same text a second time after its cache was lost.
An entry is written only under the gate's own key (orphan_check.fullkey: the row's preprocessed text, catalog flags, source path, toolset), computed in the tree the
object was built from; a row whose text, flags or headers differ in the gate's tree has another key and is compiled there as before.
Only rows with the gate's plain optimisation flags (no /O flag but /O2 and /Oy). `compare` writes nothing: it reads the entries the gate itself made for rows that also have
an object here and compares the names, and must show 0 differences before `fill`."""
import ast, hashlib, os, random, re, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
objd, mode = sys.argv[1:3]; NW = int(sys.argv[3]) if len(sys.argv) > 3 else 2; T = float(sys.argv[4]) * 60 if len(sys.argv) > 4 else 60
KD = os.path.abspath('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); CO = os.path.dirname(KD)
sys.path[:0] = [KD, CO]; sys.dont_write_bytecode = True
from objeq_rename import coff
import ppcache
S = os.environ['S']; ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
STUB = os.path.join(S, 'stubinc_equiv'); INC = os.path.abspath('rebuild/include'); PPT, DEPS, RX = {}, {}, {}; PC = ppcache.Cache()
# the gate's own functions, taken from orphan_check.py's text, so that the key cannot drift from it
src = open(os.path.join(KD, 'orphan_check.py'), encoding='utf-8').read(); t = ast.parse(src)
for n in t.body:
    if isinstance(n, ast.FunctionDef) and n.name in ('pptext', 'fullkey', 'ident', 'record'): exec(compile(ast.Module([n], []), 'orphan_check.py', 'exec'), globals())
CACHE = os.path.join(S, 'orphan_cache')
def text(o):
    _, ys = coff(o)
    d = {y['name'] for y in ys.values() if y['sec'] > 0 and y['cls'] in (2, 3)}; u = {y['name'] for y in ys.values() if y['sec'] == 0 and y['cls'] == 2}
    return ''.join(f'D\t{n}\n' for n in sorted(d)) + ''.join(f'U\t{n}\n' for n in sorted(u))
def plain(a): return a in ent and not [f for f in ent[a].get('CompilerFlags', '').split() if re.match(r'[/-]O', f) and f not in ('/O2', '/Oy')]
have = {}
for x in os.listdir(CACHE):
    if x.endswith('.tsv'): have.setdefault(x[:8], []).append(x)
objs = lambda: {x[:8] for x in os.listdir(objd) if x.endswith('.obj')}
norm = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
if mode == 'compare':
    both = sorted(a for a in objs() if a in have and plain(a)); eq = anon = nokey = 0; bad = []; t0 = time.time(); random.shuffle(both)
    def cmp(a):
        k = f'{a}.{fullkey(a)}.tsv'
        if k not in have[a]: return a, 'key'
        x, y = open(os.path.join(CACHE, k), encoding='utf-8').read(), text(os.path.join(objd, a + '.obj'))
        return a, 'same' if x == y else 'path' if sorted(norm(x).split('\n')) == sorted(norm(y).split('\n')) else 'DIFF'
    c = {}
    with ThreadPoolExecutor(NW) as ex:
        for a, r in ex.map(cmp, both[:int(os.environ.get('SAMPLE', '800'))]):
            c[r] = c.get(r, 0) + 1
            if r in ('DIFF', 'key') and len(bad) < 12: bad.append((r, a))
    print(len(both), 'rows on both sides; compared:', c, bad, '%.0fs' % (time.time() - t0)); sys.exit(1 if c.get('DIFF') else 0)
t0 = time.time(); done = set(); n = 0
def fill(a):
    if time.time() - t0 > T: return 0
    k = os.path.join(CACHE, f'{a}.{fullkey(a)}.tsv')
    if not os.path.exists(k):
        fd, q = tempfile.mkstemp(dir=CACHE, suffix='.tmp'); os.write(fd, text(os.path.join(objd, a + '.obj')).encode()); os.close(fd); os.replace(q, k)
    record(a); PPT.pop(a, None); return 1
while time.time() - t0 < T:
    todo = sorted((a for a in objs() if a not in have and a not in done and plain(a)))
    if not todo: time.sleep(5); continue
    if n == 0: print(len(todo), 'rows to fill', flush=True)
    with ThreadPoolExecutor(NW) as ex: n += sum(ex.map(fill, todo))
    done |= set(todo)
print(n, 'entries written in %.0fs' % (time.time() - t0))
