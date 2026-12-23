"""users.py HEADTREE OUT : every landed source and test that reaches a changed libpk header, compiled in HEAD's tree and in the worktree; the objects must be equal
(COFF time stamp and the hash of anonymous namespaces aside)"""
import os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
W, H, O = os.environ['W'], sys.argv[1], sys.argv[2]; os.makedirs(O, exist_ok=True)
start = ['libpk/CFader.h', 'libpk/CAudioResources.h', 'libpk/CSoundEventManager.h', 'libpk/CCodaPlayback.h']; mine = set(sys.argv[3:]); inc = re.compile(rb'^\s*#\s*include\s*["<]([^">]+)', re.M); files = {}
for d in ('include', 'src/compiled', 'tests'):
    for r, _, fs in os.walk(W + '/rebuild/' + d):
        for f in fs:
            if f.endswith(('.h', '.cpp', '.inl')): p = os.path.join(r, f); files[os.path.relpath(p, W)] = [x.decode('latin1').replace('\\', '/') for x in inc.findall(open(p, 'rb').read())]
def targets(p, i):
    a = os.path.normpath(os.path.join(os.path.dirname(p), i)); return {a, os.path.normpath('rebuild/include/' + i), os.path.normpath('rebuild/tests/' + i), os.path.normpath('rebuild/src/compiled/' + i)}
hit = {'rebuild/include/' + s for s in start}
while True:
    n = {p for p, i in files.items() if p not in hit and any(targets(p, x) & hit for x in i)}
    if not n: break
    hit |= n
L = sorted(p for p in hit if p.endswith('.cpp') and re.search(r'([0-9a-f]{8})(_test)?\.cpp$', p) and re.search(r'([0-9a-f]{8})(_test)?\.cpp$', p).group(1) not in mine)
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
from objeq_rename import coff, N
def norm(p):
    """every section (name, characteristics, bytes, relocations with their symbols) and every symbol; only .debug$S, which holds the paths, is left out; .sxdata holds places in the symbol table (they move with the length of the path in .file) and is compared by the names there"""
    secs, syms = coff(p); drop = {i + 1 for i, s in enumerate(secs) if s['name'] == '.debug$S'}
    return [(i, s['name'], s['ch'], [N(syms[k]['name']) for k in struct.unpack('<%dI' % (len(s['raw']) // 4), s['raw'])] if s['name'] == '.sxdata' else bytes(s['raw']), [(o, ty, N(syms[k]['name']), syms[k]['sec'], syms[k]['value']) for o, k, ty in s['rel']]) for i, s in enumerate(secs) if i + 1 not in drop], [(N(y['name']), y['sec'], y['value'], y['cls']) for _, y in sorted(syms.items()) if y['sec'] not in drop]
def one(p):
    m = re.search(r'^// Flags: (.*)$', open(H + '/' + p, encoding='latin1').read(), re.M); fl = [x for x in (m.group(1).split() if m else []) if x.startswith('/')]; r = []
    for t, k in ((H, 'h'), (W, 'n')):
        o = '%s/%s.%s.obj' % (O, os.path.basename(p)[:-4], k); e = dict(os.environ, FABLE_ROOT=t, FABLE_REPO=t, W=t)
        q = subprocess.run([sys.executable, '-I', W + '/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', p, o] + fl, cwd=t, env=e, capture_output=True, text=True, stdin=subprocess.DEVNULL); r.append((q.returncode, o))
    if r[0][0] or r[1][0]: s = 'BOTH FAIL (this command line)' if r[0][0] and r[1][0] else 'DIFFERS: compiles in one tree only'
    else:
        s = 'EQUAL' if norm(r[0][1]) == norm(r[1][1]) else 'DIFFERS'
    for _, o in r:
        if s.startswith('EQUAL') and os.path.exists(o): os.remove(o)
    return p, s
n = {}
with ThreadPoolExecutor(2) as x:
    for p, s in x.map(one, L): n[s] = n.get(s, 0) + 1; print(s, p, flush=True)
print('TOTAL', len(L), n)
