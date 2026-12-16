#!/usr/bin/env python3
"""orphan_check.py KIT OUT HEAD_SELF HEAD_BINDINGS ROWS... : (N1_TOOLS3, advisor ruling on fix 2; kit/land_check.sh step 3d) the symbols whose
retail address the kit removes, against every landed object that may still define or reference them.

Removed symbols: a symbol that HEAD's self_symbols.tsv or reloc_bindings.tsv (HEAD_SELF / HEAD_BINDINGS, `git show HEAD:` copies) gives an
address and the tree's tables (after step 3 applied the kit) give none: the old self of a respell, a reloc_bindings delete or replace. Up to
the `?A0x` hash.
Candidates: every catalog row whose translation unit names the symbol's identifiers (the class for ??0 / ??1 / ??4 / ??_G / ??_E / ??_7, else
the function's name and its class; strongdef_check.py's tokens / namers, closed over the shared headers that name them), plus the rows
HEAD's reloc_bindings.tsv lists as the symbol's witnesses. Rows of the kit (ROWS, which hold the owners) are skipped. Each candidate is
compiled with its catalog flags in the tree as it stands (kit applied), OUT/orphan/, and its symbol table read (objeq_rename.coff): an
object that defines (a section) or references (an undefined external) a removed symbol is an orphan of that symbol.
An orphan is cleared only when the symbol is booked in rebuild/oracles/nohome_copies.tsv (symbol shape source note) with an `addr:<hex>` shape
and the object's own copy grades EQ against retail there (pk_all's masked comparison and relocation-target check), or with an
`emitter:<hex>` shape and the copy is comdat_cmp IDENTICAL to that landed row's copy. A reference-only object is never cleared.
Writes OUT/ORPHANS.tsv (symbol row defines|references verdict) and OUT/ORPHAN_SYMBOLS.txt; exit 1 when an uncleared orphan is left.
Symbol cache: a candidate's defined / undefined names are cached under $ORPHAN_CACHE (default $S/orphan_cache), keyed by the row, its catalog
flags and the sha1 of its source preprocessed with gcc cpp (lane_merge/equiv_check.py's reading), so a row is compiled only when its
preprocessed text changed; a warm cache turns the census into preprocessing.
Each new entry drops the row's older entries beyond the newest ORPHAN_CACHE_KEEP (default 2), so the cache stays near one entry a row
(about 5 KB each; 8,400 rows were 45 MB).
Env: ORPHAN_JOBS (parallel work, default 3), ORPHAN_CACHE, ORPHAN_CACHE_KEEP."""
import csv, hashlib, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
KD = os.path.dirname(os.path.abspath(__file__)); CO = os.path.dirname(KD); LT = os.path.dirname(CO)
sys.path.insert(0, CO); sys.path.insert(0, os.path.join(LT, 'pk_all'))
from objeq_rename import coff
kit, out, hself, hbind = sys.argv[1:5]; rows = {a.lower() for a in sys.argv[5:]}
NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
def addrs(selfp, bindp):
    m = {}
    last = {}
    for l in open(selfp, encoding='utf-8', errors='replace').read().splitlines():
        q = l.split('\t')
        if len(q) > 1 and q[0] != 'address' and q[1]: last[q[0].lower()] = q[1]
    for a, s in last.items(): m.setdefault(NA(s), set()).add(a)
    wit = {}
    for r in csv.DictReader(open(bindp, encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if r.get('symbol') and r.get('target'):
            m.setdefault(NA(r['symbol']), set()).add(r['target'].lower()); wit.setdefault(NA(r['symbol']), set()).add((r.get('witness') or '').lower())
    return m, wit
h, hwit = addrs(hself, hbind); n, _ = addrs('rebuild/oracles/self_symbols.tsv', 'rebuild/oracles/reloc_bindings.tsv')
gone = sorted(s for s in h if h[s] and not n.get(s))
os.makedirs(os.path.join(out, 'orphan'), exist_ok=True)
open(os.path.join(out, 'ORPHAN_SYMBOLS.txt'), 'w').write(''.join(f'{s}\t{",".join(sorted(h[s]))}\n' for s in gone))
print(f'orphan check: {len(gone)} symbols lose their last address')
if not gone: open(os.path.join(out, 'ORPHANS.tsv'), 'w').write('symbol\trow\tuse\tverdict\n'); sys.exit(0)
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
def tokens(sym):   # strongdef_check.py's, plus (N1_TOOLS3) every enclosing class / namespace of a plain qualified name: a stand-in namespace
    #               (`??1CBaseClass@NFactory006ac910@@`) narrows the census to the rows that name it, not every row naming CBaseClass
    m = re.match(r'\?\?(?:0|1|4|_G|_E|_7)(\w+(?:@\w+)*)@@', sym) or re.match(r'\?(\w+(?:@\w+)+)@@', sym)
    if m and '?$' not in m.group(1): return [c for c in m.group(1).split('@') if c and not c.isdigit()]
    m = re.match(r'\?\?(?:0|1|4|_G|_E|_7)(?:\?\$)?(\w+)@', sym)
    if m: return [m.group(1)]
    m = re.match(r'\?(\w+)@(?:\?\$)?(\w+)@', sym)
    if m: return [m.group(1), m.group(2)]
    m = re.match(r'\?(\w+)@@', sym) or re.match(r'\?\?\$(\w+)@', sym)
    return [m.group(1)] if m else []
bysrc = {}
for x, kv in ent.items(): bysrc.setdefault('rebuild/src/compiled/' + kv.get('Source', '-'), set()).add(x)
nc = {}
def namers(tok):   # strongdef_check.py's: the rows whose source names tok or includes a header that names it (closed over includers)
    if tok in nc: return nc[tok]
    g = lambda args: subprocess.run(['grep', '-rl'] + args, capture_output=True, text=True).stdout.split()
    hs = {os.path.basename(x) for x in g(['-w', tok, 'rebuild/include'])}; files = set(g(['-w', tok, 'rebuild/src/compiled']))
    while hs:
        more = {os.path.basename(x) for x in g(['-E', '#include *[<"]([^">]*/)?(%s)[">]' % '|'.join(re.escape(x) for x in sorted(hs)), 'rebuild/include'])}
        if more <= hs: break
        hs |= more
    if hs: files |= set(g(['-E', '#\\s*include *[<"]([^">]*/)?(%s)[">]' % '|'.join(re.escape(x) for x in sorted(hs)), 'rebuild/src/compiled']))
    nc[tok] = set().union(*[bysrc.get(f, set()) for f in files]) if files else set()
    return nc[tok]
cand = {}
for s in gone:
    t = tokens(s); c = set.intersection(*[namers(x) for x in t]) if t else set()
    c |= {w for w in hwit.get(s, ()) if w in ent}
    for a in c - rows: cand.setdefault(a, set()).add(s)
print(f'orphan check: {len(cand)} landed candidate objects')
book = {}
bp = 'rebuild/oracles/nohome_copies.tsv'
if os.path.exists(bp):
    for r in csv.DictReader(open(bp, encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE): book[NA(r['symbol'])] = r['shape']
def grade(obj, sym, shape):
    if shape.startswith('addr:'):
        import pk_all as P
        syms, secs, raw, relocs = P.coff(obj); fns = P.functions(syms, secs)
        if sym not in fns: return False
        sec, a0, a1, _ = fns[sym]; t = int(shape[5:], 16); body = raw(sec)[a0:a1]; r = P.rd(t, len(body))
        rels = [(o - a0, nm, ty) for o, nm, ty in relocs(sec) if a0 <= o < a1]
        if r is None or P.V.mask(r, [o for o, _, _ in rels]) != P.V.mask(body, [o for o, _, _ in rels]): return False
        b, c, _ = P.tables()
        for o, nm, ty in rels:
            want = b.get(nm, set()) | c.get(nm, set())
            if len(want) == 1 and P.target_of(ty, t, o, r, body) not in want: return False
        return True
    if shape.startswith('emitter:'):
        e = shape[8:].lower(); eo = os.path.join(out, 'orphan', f'emitter_{e}.obj')
        if not os.path.exists(eo) and not compile_row(e, eo): return False
        return subprocess.run([sys.executable, os.path.join(KD, 'comdat_cmp.py'), sym, obj, eo], capture_output=True).returncode == 0
    return False
import threading
SERIAL = threading.Lock()
def compile_row(a, o):
    kv = ent[a]; fl = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
    cmd = [sys.executable, '-I', os.path.join(LT, 'c32x', 'fx', 'cc.py'), 'rebuild/src/compiled/' + kv['Source'], o] + fl
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode == 0 and os.path.exists(o): return True
    with SERIAL:   # a failure is retried once alone: parallel /Zi compiles can collide on the compiler's PDB (0x00A5BBA0 in the S2_PMC replay)
        r = subprocess.run(cmd, capture_output=True, text=True)
    return r.returncode == 0 and os.path.exists(o)
CACHE = os.environ.get('ORPHAN_CACHE') or os.path.join(os.environ.get('S', ''), 'orphan_cache'); os.makedirs(CACHE, exist_ok=True); KEEP = int(os.environ.get('ORPHAN_CACHE_KEEP', '2'))
STUB = os.path.join(os.environ.get('S', ''), 'stubinc_equiv'); os.makedirs(STUB, exist_ok=True); INC = os.path.abspath('rebuild/include')
def ppkey(a):   # equiv_check.py's pp(): gcc cpp text of the source, the tree path neutralised; plus the catalog flags
    f = 'rebuild/src/compiled/' + ent[a]['Source']
    args = ['cpp', '-P', '-nostdinc', '-undef', '-D_MSC_VER=1310', '-D_M_IX86=600', '-D_WIN32', '-x', 'c++', '-I', INC, '-I', STUB, '-idirafter', INC, f]
    for _ in range(60):
        r = subprocess.run(args, capture_output=True, text=True, errors='replace'); m = re.search(r"fatal error: ([^:\n]+): No such file", r.stderr)
        if not m: break
        q = os.path.join(STUB, m.group(1).strip())
        if '..' in q: break
        os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'a').close()
    body = ' '.join(r.stdout.split()).replace(os.path.abspath('.'), 'TREE')
    return hashlib.sha1((body + '\n##FLAGS##\n' + ent[a].get('CompilerFlags', '') + '\n' + f).encode()).hexdigest()
stat = {'hit': 0, 'compiled': 0}
def symbols(a):
    k = os.path.join(CACHE, f'{a}.{ppkey(a)}.tsv')
    if os.path.exists(k):
        stat['hit'] += 1; q = [l.split('\t', 1) for l in open(k, encoding='utf-8').read().splitlines()]
        return {n for u, n in q if u == 'D'}, {n for u, n in q if u == 'U'}, None
    o = os.path.join(out, 'orphan', a + '.obj')
    if not compile_row(a, o): return None, None, None
    stat['compiled'] += 1; _, ys = coff(o)
    d = {y['name'] for y in ys.values() if y['sec'] > 0 and y['cls'] in (2, 3)}; u = {y['name'] for y in ys.values() if y['sec'] == 0 and y['cls'] == 2}
    open(k + '.tmp', 'w', encoding='utf-8').write(''.join(f'D\t{n}\n' for n in sorted(d)) + ''.join(f'U\t{n}\n' for n in sorted(u))); os.replace(k + '.tmp', k)
    old = sorted((x for x in os.listdir(CACHE) if x.startswith(a + '.') and x.endswith('.tsv')), key=lambda x: os.path.getmtime(os.path.join(CACHE, x)))
    for x in old[:-KEEP]:   # the cache keeps the newest KEEP texts of a row (the tip's and the one before it), so it stays about one entry a row
        try: os.remove(os.path.join(CACHE, x))
        except OSError: pass
    return d, u, o
def one(a):
    res = []; d, u, o = symbols(a)
    if d is None: return [(s, a, 'compile', 'COMPILE_FAIL') for s in sorted(cand[a])]
    defd = {NA(n): n for n in d}; refd = {NA(n) for n in u}
    for s in gone:   # every removed symbol, not only the ones whose tokens picked this row
        if s in defd:
            if s in book and o is None: o = os.path.join(out, 'orphan', a + '.obj'); compile_row(a, o)   # a cached row is compiled to grade its copy
            ok = s in book and grade(o, defd[s], book[s]); res.append((s, a, 'defines', f'booked {book[s]} EQ' if ok else ('booked, shape DIFFERENT' if s in book else 'ORPHAN')))
        elif s in refd: res.append((s, a, 'references', 'ORPHAN'))
    if o and os.path.exists(o): os.remove(o)
    return res
with ThreadPoolExecutor(int(os.environ.get('ORPHAN_JOBS', '3'))) as ex: allres = [x for r in ex.map(one, sorted(cand)) for x in r]
with open(os.path.join(out, 'ORPHANS.tsv'), 'w') as f:
    f.write('symbol\trow\tuse\tverdict\n'); [f.write('\t'.join(x) + '\n') for x in sorted(allres)]
bad = [x for x in allres if not x[3].startswith('booked addr') and not x[3].startswith('booked emitter')]
print(f'orphan check: symbol cache {stat["hit"]} hits, {stat["compiled"]} compiled ({CACHE})')
for s in gone: print(f'  {s}: {sum(1 for x in allres if x[0] == s)} landed objects define or reference it, {sum(1 for x in bad if x[0] == s)} not cleared')
sys.exit(1 if bad else 0)
