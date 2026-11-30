#!/usr/bin/env python3
"""hdrdecl491s.py <rows.tsv (rank489)> <out.tsv> [--cap N]: the fast form of hdrdecl491 (same question: does a shared header declare the
OLD self spelling?). Per row:
  1. headers under rebuild/include naming the identifier as a word; none -> CLEAN_NOHDR;
  2. each such header parsed ALONE through a stub TU (`#include "<header>"`, -ast-dump-filter=<identifier>, no row macros; cached per
     header + identifier): a FunctionDecl / CXXMethodDecl / constructor ... with the old mangledName located in rebuild/include -> HEADER;
  3. a header where the identifier sits inside a preprocessor conditional (an opt-in) or whose stub parse had errors is not cleared by the
     stub: the landed TUs naming the identifier that #include it (directly) are parsed with their own flags (cap N, default 40) -> HEADER /
     CLEAN_PARSED / UNKNOWN_CAP; otherwise CLEAN_STUB.
Writes only <out.tsv> and a stub file next to it."""
import sys, os, re, json, subprocess, collections, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sr491
R = '/home/user/FableDecomp'; INC = R + '/rebuild/include/'
rk, out = sys.argv[1:3]; cap = int(sys.argv[sys.argv.index('--cap') + 1]) if '--cap' in sys.argv else 40
rows = list(csv.DictReader(open(rk), delimiter='\t'))
cur = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) > 1: cur[f[0]] = f[1]
cat = {}
t = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'\s+Module = '[^']*'\s+Source = '([^']*)'", t): cat[m.group(1)] = m.group(2)
tok = re.compile(r'[A-Za-z_]\w*')
def ident(s):
    m = (re.match(r'\?([A-Za-z_]\w*)@', s) or re.match(r'\?\?\$([A-Za-z_]\w*)@', s) or re.match(r'\?\?[01]\??\$?([A-Za-z_]\w*)@', s))
    return m.group(1) if m else None
want = {ident(r['landed_self']) for r in rows} - {None}
hdr = collections.defaultdict(list); htext = {}
for d, _, fs in os.walk(INC):
    for f in fs:
        p = os.path.join(d, f)
        try: tx = open(p, encoding='utf-8', errors='replace').read()
        except OSError: continue
        tk = set(tok.findall(tx)) & want
        if tk: htext[p] = tx
        for x in tk:
            if p.endswith(('.h', '.hpp', '.inl')): hdr[x].append(p)
srctext = {}
def stext(a):
    if a not in srctext:
        try: srctext[a] = open(R + '/rebuild/src/compiled/' + cat[a], encoding='utf-8', errors='replace').read()
        except (OSError, KeyError): srctext[a] = ''
    return srctext[a]
idsrc = collections.defaultdict(list)
for a in cat:
    for x in set(tok.findall(stext(a))) & want: idsrc[x].append(a)
def guarded(tx, idn):
    """the identifier occurs inside an #if / #ifdef / #ifndef block other than the file's include guard"""
    depth = 0; guard = None; w = re.compile(r'(?<!\w)' + re.escape(idn) + r'(?!\w)')
    for i, l in enumerate(tx.split('\n')):
        s = l.strip()
        if re.match(r'#\s*if', s):
            if guard is None and depth == 0 and re.match(r'#\s*ifndef\s+\w+_H\w*|#\s*ifndef\s+\w*INCLUDED\w*|#\s*ifndef\s+FABLE_\w+_H', s): guard = True; depth += 1; continue
            depth += 1
        elif re.match(r'#\s*endif', s): depth -= 1
        elif w.search(l) and depth > (1 if guard else 0): return True
    return False
dec = json.JSONDecoder(); STUB = os.path.join(os.path.dirname(os.path.abspath(out)), 'hdrstub491s.cpp')
def parse(src, flags, idn, old):
    p = subprocess.run(sr491.clang_args(flags, 'self') + ['-Xclang', '-ast-dump-filter=' + idn, src], capture_output=True)
    err = any(' error: ' in l for l in p.stderr.decode('utf-8', 'replace').splitlines())
    s = p.stdout.decode('utf-8', 'replace'); i = 0; curf = [None]; found = []; seen = set()
    KINDS = ('FunctionDecl', 'CXXMethodDecl', 'CXXConstructorDecl', 'CXXDestructorDecl', 'CXXConversionDecl')
    def walk(n):
        for L in [n.get('loc') or {}] + [(n.get('range') or {}).get(k) or {} for k in ('begin', 'end')]:
            for X in (L.get('spellingLoc'), L.get('expansionLoc'), L):
                if X and 'file' in X: curf[0] = X['file']
        if n.get('kind') in KINDS and n.get('mangledName') == old: found.append(curf[0])
        if n.get('kind') in KINDS and n.get('name') == idn and curf[0]: seen.add(curf[0])
        for c in n.get('inner', []) or []:
            if c: walk(c)
    while True:
        while i < len(s) and s[i] != '{': i += 1
        if i >= len(s): break
        try: o, j = dec.raw_decode(s, i)
        except ValueError: break
        walk(o); i = j
    return [f for f in found if f and f.startswith(INC)], (err, seen)
stubc = {}
def stub(h, idn, old):
    k = (h, idn, old)
    if k not in stubc:
        open(STUB, 'w').write('#include "%s"\n' % h[len(INC):]); stubc[k] = parse(STUB, [], idn, old)
    return stubc[k]
res = collections.Counter()
with open(out, 'w') as o:
    o.write('address\tverdict\tdetail\tlanded_self\n')
    for r in rows:
        a, old = r['address'], r['landed_self']; idn = ident(old)
        def put(v, d): o.write('%s\t%s\t%s\t%s\n' % (a, v, d, old)); o.flush(); res[v] += 1
        if cur.get(a) != old: put('STALE', 'self_symbols now %s' % cur.get(a)); continue
        if not idn: put('UNKNOWN_SPECIAL', 'no identifier'); continue
        hs = hdr.get(idn, [])
        if not hs: put('CLEAN_NOHDR', ''); continue
        hit = None; open_h = []
        for h in hs:
            f, (err, seen) = stub(h, idn, old)
            if f: hit = '%s (header stub)' % f[0][len(INC):]; break
            # open: an opt-in guard around the identifier, or a parse with errors where the stub saw no declaration of it in this header
            if guarded(htext[h], idn) or (err and h not in seen): open_h.append(h)
        if hit: put('HEADER', hit); continue
        if not open_h: put('CLEAN_STUB', '%d headers' % len(hs)); continue
        names = [h[len(INC):] for h in open_h]
        cand = [x for x in idsrc.get(idn, []) if any(nm in stext(x) for nm in names)]
        cand = ([a] if a in cand else []) + sorted(x for x in cand if x != a)
        n = 0
        for x in cand[:cap]:
            n += 1; f, _e = parse(R + '/rebuild/src/compiled/' + cat[x], sr491.catflags(x), idn, old)
            if f: hit = '%s (seen from %s)' % (f[0][len(INC):], x); break
        if hit: put('HEADER', hit)
        elif len(cand) > cap: put('UNKNOWN_CAP', '%d of %d includers parsed; open headers %s' % (n, len(cand), ','.join(names)))
        else: put('CLEAN_PARSED', '%d includers; open headers %s' % (n, ','.join(names)))
print(dict(res))
