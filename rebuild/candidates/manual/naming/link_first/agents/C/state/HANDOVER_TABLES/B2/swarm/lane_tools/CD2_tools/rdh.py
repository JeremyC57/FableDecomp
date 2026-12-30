"""rdh.py LANE HEADER.h..: every reader of the headers (sources and tests, also through other headers), old header (x/) against new (t/): sections by symbol, size, selection, bytes and relocations"""
import os, re, sys, struct, subprocess
L = 'SCRATCH/lanes/CD2/'; B = L + sys.argv[1] + '/'; T = L + 'tree/rebuild/'
I = T + 'include/'
def txt(p): return open(p, errors='replace').read()
# headers that bring CSalOutputKS.h along
H = {}
for d, _, fs in os.walk(I):
    for f in fs: H[os.path.relpath(os.path.join(d, f), I)] = re.findall(r'^\s*#\s*include\s*[<"]([^">]+)', txt(os.path.join(d, f)), re.M)
S = set(sys.argv[2:])
while True:
    n = {os.path.basename(h) for h, q in H.items() if any(os.path.basename(x) in S for x in q)} - S
    if not n: break
    S |= n
print('headers that bring it:', sorted(S))
R = []
g = subprocess.run(['grep', '-rlE', '|'.join(map(re.escape, sorted(S))), T + 'src/compiled', T + 'tests'], capture_output=True, text=True).stdout.split()
g = [p for p in g if any(os.path.basename(x) in S for x in re.findall(r'^\s*#\s*include\s*[<"]([^">]+)', txt(p), re.M))]
src = [p for p in g if '/src/' in p]; tst = [p for p in g if '/tests/' in p]
pat = '|'.join(re.escape(os.path.basename(p)) for p in src)      # thin rows of the readers
thin = subprocess.run(['grep', '-rlE', pat, T + 'src/compiled', T + 'tests'], capture_output=True, text=True).stdout.split()
thin = [p for p in thin if p not in g and re.search(r'^\s*#\s*include.*(' + pat + ')', txt(p), re.M)]
P = sorted(set(src + tst + thin)); ONLY = os.environ.get('ONLY'); P = [p for p in P if not ONLY or ('/%s/' % ONLY) in p]; print('sources', len(src), 'tests', len(tst), 'through another row', len(thin))
ps = open(T + 'build_candidates.ps1', encoding='utf-8-sig').read(); FL = {}
for b in re.findall(r'\[pscustomobject\]@\{(.*?)\n    \}', ps, re.S):
    k = dict(re.findall(r"(\w+) = '([^']*)'", b)); FL[k.get('Source', '').split('/')[-1]] = k.get('CompilerFlags') or '/O2 /Oy'
def coff(p):
    b = open(p, 'rb').read(); m, n, _, sp, ns, oh, _ = struct.unpack_from('<HHIIIHH', b, 0); st = sp + 18 * ns; Y = {}; i = 0; sel = {}
    def nm(x): return (b[st + struct.unpack_from('<I', x, 4)[0]:].split(b'\0')[0] if x[:4] == b'\0' * 4 else x[:8].rstrip(b'\0')).decode('latin1')
    while i < ns:
        x = b[sp + 18 * i:sp + 18 * i + 18]; v, s, t, c, a = struct.unpack_from('<IhHBB', x, 8); Y[i] = (nm(x), v, s, c)
        if c == 3 and a and v == 0 and s > 0: sel.setdefault(s, b[sp + 18 * i + 18 + 14])
        i += 1 + a
    O = {}
    for s in range(1, n + 1):
        h = b[20 + oh + 40 * (s - 1):60 + oh + 40 * (s - 1)]; sn = h[:8].rstrip(b'\0').decode(); sz, ro, rp, lp, nr = struct.unpack_from('<IIIIH', h, 16)
        if sn.startswith('.debug') or sn == '.drectve': continue
        N = [y[0] for y in Y.values() if y[2] == s and y[3] == 2] or [y[0] for y in Y.values() if y[2] == s and y[3] == 3 and y[0] != sn] or [sn]
        rel = [struct.unpack_from('<IIH', b, rp + 10 * k) for k in range(nr)]; f = lambda q: re.sub(r'^\$\w+$', '$L', q)
        O.setdefault((sn, f(sorted(N)[0])), []).append((sz, sel.get(s, 0), b[ro:ro + sz] if ro else b'', tuple((a, f(Y[j][0]), t) for a, j, t in rel)))
    for k in O:
        if k[0] == '.sxdata': O[k] = [(z, s, repr([Y[q][0] for q in struct.unpack('<%dI' % (len(d) // 4), d)]).encode(), r) for z, s, d, r in O[k]]   # a list of symbol numbers: compare the names
    return {k: sorted(v) for k, v in O.items()}
ch = []; bad = []; G = ''; home = None
os.makedirs(B + 'rd', exist_ok=True); same = 0; nc = []
for p in P:
    q = os.path.basename(p)[:-4]; a, b = B + f'rd/{q}.h.obj', B + f'rd/{q}.n.obj'; fl = (FL.get(q + '.cpp') or '/O2 /Oy').split() if '/src/' in p else ['/Od']
    subprocess.run(['bash', B + 'cch.sh', p, a] + fl, capture_output=True, stdin=subprocess.DEVNULL); subprocess.run(['bash', B + 'cc.sh', p, b] + fl, capture_output=True, stdin=subprocess.DEVNULL)
    if not (os.path.exists(a) and os.path.exists(b)): nc.append((q, os.path.exists(a), os.path.exists(b))); print('NOT COMPILED', nc[-1], flush=True); continue
    x, y = coff(a), coff(b); os.remove(a); os.remove(b)
    if x == y: same += 1; continue
    ad = [k for k in y if k not in x]; go = [k for k in x if k not in y]; df = [k for k in y if k in x and x[k] != y[k]]
    ok = False
    ch.append(q); print('CHANGED', q, 'gains only the copy, equal to 00c5ed80' if ok else ('OTHERWISE', ad, go, df)); bad += [] if ok else [q]
print('readers', len(P), 'same', same, 'changed', len(ch), 'otherwise', bad, 'not compiled', nc); print('RDDONE')
