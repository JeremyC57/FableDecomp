#!/usr/bin/env python3
"""hdrdecl491.py <rows.tsv (rank489 output)> <out.tsv> [--cap N]: NF568 task 1b. For each signature_unique row (rank489 rows.tsv), is the
OLD self spelling declared in a shared header (rebuild/include)? That is the 0x00408C90 case: a header edit, listed, never done.
  1. identifier -> headers under rebuild/include naming it as a word; a row whose identifier no header names is CLEAN_NOHDR;
  2. else every landed row source naming the identifier (the self first) is parsed by clang (-ast-dump-filter=<identifier>, the row's own
     catalog CompilerFlags through sr491.clang_args, so opt-in macros a row defines are seen); a FunctionDecl / CXXMethodDecl whose
     mangledName is the old self and whose location is a file under rebuild/include is HEADER (file:line of the first hit);
  3. no hit after every candidate: CLEAN_PARSED (n TUs); more candidates than --cap (default 60) without a hit: UNKNOWN_CAP.
No compiles of VC7.1, no locks (clang syntax only). Writes only <out.tsv>."""
import sys, os, re, json, subprocess, collections, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sr491
R = '/home/user/FableDecomp'
rk, out = sys.argv[1:3]; cap = int(sys.argv[sys.argv.index('--cap') + 1]) if '--cap' in sys.argv else 60
# --recheck <first pass tsv>: only its UNKNOWN_CAP rows, candidates restricted to sources that directly #include a header naming the
# identifier (then the rest); each header naming it is also parsed alone through a stub TU (`#include "<header>"`, no row macros).
prev = sys.argv[sys.argv.index('--recheck') + 1] if '--recheck' in sys.argv else None
rows = list(csv.DictReader(open(rk), delimiter='\t'))
if prev:
    pv = {r['address']: r['verdict'] for r in csv.DictReader(open(prev), delimiter='\t')}
    rows = [r for r in rows if pv.get(r['address']) in ('UNKNOWN_CAP', 'UNKNOWN_SPECIAL')]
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
    return m.group(1) if m else None   # a constructor / destructor takes its class name, a template its own name
want = {ident(r['landed_self']) for r in rows} - {None}
hdr = collections.defaultdict(list)
for d, _, fs in os.walk(R + '/rebuild/include'):
    for f in fs:
        p = os.path.join(d, f)
        try: tk = set(tok.findall(open(p, encoding='utf-8', errors='replace').read())) & want
        except OSError: continue
        for x in tk: hdr[x].append(p)
srcs = collections.defaultdict(list)
for a, s in cat.items():
    try: tk = set(tok.findall(open(R + '/rebuild/src/compiled/' + s, encoding='utf-8', errors='replace').read())) & want
    except OSError: continue
    for x in tk: srcs[x].append(a)
dec = json.JSONDecoder()
STUB = os.path.join(os.path.dirname(os.path.abspath(out)), 'hdrstub491.cpp')
def hits(a, old, idn, hdrfile=None):
    if hdrfile:
        open(STUB, 'w').write('#include "%s"\n' % hdrfile.split('/rebuild/include/')[1]); src = STUB; fl = []
    else: src = R + '/rebuild/src/compiled/' + cat[a]; fl = sr491.catflags(a)
    p = subprocess.run(sr491.clang_args(fl, 'self') + ['-Xclang', '-ast-dump-filter=' + idn, src], capture_output=True)
    s = p.stdout.decode('utf-8', 'replace'); i = 0; curf = [None]; found = []
    def walk(n):
        for key in ('loc',):
            L = n.get(key) or {}
            for LL in (L.get('spellingLoc'), L.get('expansionLoc'), L):
                if LL and 'file' in LL: curf[0] = LL['file']
        r = n.get('range') or {}
        for LL in (r.get('begin'), r.get('end')):
            if LL:
                for X in (LL.get('spellingLoc'), LL.get('expansionLoc'), LL):
                    if X and 'file' in X: curf[0] = X['file']
        if n.get('kind') in ('FunctionDecl', 'CXXMethodDecl', 'CXXConstructorDecl', 'CXXDestructorDecl', 'CXXConversionDecl', 'FunctionTemplateDecl') and n.get('mangledName') == old:
            L = n.get('loc') or {}; L = L.get('expansionLoc') or L
            found.append((curf[0], L.get('line')))
        for c in n.get('inner', []) or []:
            if c: walk(c)
    while True:
        while i < len(s) and s[i] != '{': i += 1
        if i >= len(s): break
        try: o, j = dec.raw_decode(s, i)
        except ValueError: break
        walk(o); i = j
    return found
res = collections.Counter()
with open(out, 'w') as o:
    o.write('address\tverdict\tdetail\tlanded_self\n')
    for r in rows:
        a, old = r['address'], r['landed_self']; idn = ident(old)
        if cur.get(a) != old: o.write('%s\tSTALE\tself_symbols now %s\t%s\n' % (a, cur.get(a), old)); res['STALE'] += 1; continue
        if not idn: o.write('%s\tUNKNOWN_SPECIAL\tno plain identifier\t%s\n' % (a, old)); res['UNKNOWN_SPECIAL'] += 1; continue
        if not hdr.get(idn): o.write('%s\tCLEAN_NOHDR\t\t%s\n' % (a, old)); res['CLEAN_NOHDR'] += 1; continue
        cand = [a] + sorted(x for x in srcs.get(idn, []) if x != a and x in cat)
        v = None; n = 0
        if prev:
            for h in hdr[idn]:
                hh = [x for x in hits(None, old, idn, h) if x[0] and '/rebuild/include/' in x[0]]
                if hh: v = ('HEADER', '%s:%s (header stub)' % (hh[0][0].split('/rebuild/include/')[1], hh[0][1])); break
            hn = {h.split('/rebuild/include/')[1] for h in hdr[idn]}
            def inc(b):
                try: s = open(R + '/rebuild/src/compiled/' + cat[b], encoding='utf-8', errors='replace').read()
                except OSError: return False
                return any(x in s for x in hn)
            cand = [a] + [x for x in cand[1:] if inc(x)] + [x for x in cand[1:] if not inc(x)]
        for b in (cand[:cap] if not v else []):
            n += 1
            h = [x for x in hits(b, old, idn) if x[0] and '/rebuild/include/' in x[0]]
            if h: v = ('HEADER', '%s:%s (seen from %s)' % (h[0][0].split('/rebuild/include/')[1], h[0][1], b)); break
        if not v: v = ('UNKNOWN_CAP', '%d of %d TUs parsed' % (n, len(cand))) if len(cand) > cap else ('CLEAN_PARSED', '%d TUs' % n)
        o.write('%s\t%s\t%s\t%s\n' % (a, v[0], v[1], old)); o.flush(); res[v[0]] += 1
print(dict(res))
