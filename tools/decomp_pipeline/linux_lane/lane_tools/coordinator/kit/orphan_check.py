#!/usr/bin/env python3
"""orphan_check.py KIT OUT HEAD_SELF HEAD_BINDINGS ROWS... : (N1_TOOLS3, advisor ruling on fix 2; kit/land_check.sh step 3d) the symbols whose
retail address the kit removes, against every landed object that may still define or reference them.

Removed symbols: a symbol that HEAD's self_symbols.tsv or reloc_bindings.tsv (HEAD_SELF / HEAD_BINDINGS, `git show HEAD:` copies) gives an
address and the tree's tables (after step 3 applied the kit) give none: the old self of a respell, a reloc_bindings delete or replace. Up to
the `?A0x` hash. (N4_TOOLS3, advisor ruling on item 3) A symbol that leaves the tables but is still a landed row's live self, as the
tracker reads it (naming_status.leaf_of + resolve_leaf on the tree being gated: the row's `// Leaf:` line), keeps that address and is not
censused: 13,150 MATCH / RELOCATION_MATCH rows have a self in no table, so a removed spelling whose home row has no self_symbols line read
as orphaned (K02 0x0049CDD0 / 0x004A6E30).
(N4_TOOLS3) `--symbols FILE` censuses the listed symbols instead and only reports (exit 0): gate step 6b's definer census of new selves.
Candidates: every catalog row whose translation unit names the symbol's identifiers (the class for ??0 / ??1 / ??4 / ??_G / ??_E / ??_7, else
the function's name and its class; strongdef_check.py's tokens / namers, closed over the shared headers that name them), plus the rows
HEAD's reloc_bindings.tsv lists as the symbol's witnesses, plus the rows whose symbol cache entry defines it (2026-12-23). Rows of the kit (ROWS, which hold the owners) are skipped. Each candidate is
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
import csv, hashlib, os, random, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
KD = os.path.dirname(os.path.abspath(__file__)); CO = os.path.dirname(KD); LT = os.path.dirname(CO)
sys.path.insert(0, CO); sys.path.insert(0, os.path.join(LT, 'pk_all'))
from objeq_rename import coff
# (N4_TOOLS3) --symbols FILE: census the symbols listed in FILE (one per line, first column) instead of the removed ones, and report every
# landed object outside ROWS that defines or references them (HEAD_SELF / HEAD_BINDINGS are not read: pass `-`). Nothing is cleared or
# graded, the exit code is 0: strongdef_check.py's new-self check (gate step 6b) reads the `defines` lines as candidate copies.
symfile = None
if len(sys.argv) > 2 and sys.argv[1] == '--symbols': symfile = sys.argv[2]; del sys.argv[1:3]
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
def live_selves(m):
    """(N4_TOOLS3, advisor ruling on item 3) every landed row's self as the tracker reads it from the tree being gated: naming_status's own
    reader, the row's `// Leaf:` line resolved against the reloc_bindings spellings at its address (a prefix or plain leaf agrees with a
    table spelling; ??_E is reported as ??_G, so both are added). A removed spelling that is still a landed row's self keeps that address:
    the K02 0x0049CDD0 case, whose home row never had a self_symbols line. The kit's own rows count with their new text."""
    sys.path.insert(0, os.path.dirname(os.path.dirname(LT)))
    import naming_status as ns
    by = ns.table_spellings(open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read()); k = 0
    for a, kv in ns.landed_rows().items():
        sp = {}
        for s in by.get(a, {}): sp.setdefault(ns.norm(s), set())
        s, _ = ns.resolve_leaf(ns.leaf_of(kv['Source']), sp)
        if not s: continue
        for v in {s, '??_E' + s[4:] if s.startswith('??_G') else s}:
            if a not in m.setdefault(NA(v), set()): m[NA(v)].add(a); k += 1
    return k
if symfile:
    gone = sorted({NA(l.split('\t')[0].strip()) for l in open(symfile, encoding='utf-8', errors='replace') if l.strip()}); hwit = {}
else:
    h, hwit = addrs(hself, hbind); n, _ = addrs('rebuild/oracles/self_symbols.tsv', 'rebuild/oracles/reloc_bindings.tsv')
    gone0 = [s for s in h if h[s] and not n.get(s)]
    live = live_selves(n) if gone0 else 0
    gone = sorted(s for s in gone0 if not n.get(s))
    if gone0: print(f'orphan check: {len(gone0)} symbols leave the tables; {len(gone0) - len(gone)} of them are still a landed row\'s live self '
                    f'(Leaf line, naming_status reader; {live} live self addresses added)')
os.makedirs(os.path.join(out, 'orphan'), exist_ok=True)
open(os.path.join(out, 'ORPHAN_SYMBOLS.txt'), 'w').write(''.join(f'{s}\t{",".join(sorted(h[s])) if not symfile else "-"}\n' for s in gone))
print(f'orphan check: {len(gone)} symbols ' + ('to census (--symbols)' if symfile else 'lose their last address'))
if not gone: open(os.path.join(out, 'ORPHANS.tsv'), 'w').write('symbol\trow\tuse\tverdict\n'); sys.exit(0)
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
# (N1_TOOLS5) every MSVC operator / special-member code, not only ??0 ??1 ??4 ??_G ??_E ??_7: `??<x>` (x = 0-9 A-Z: ctor, dtor, new,
# delete, =, >>, <<, !, ==, !=, [], conversion, ->, *, ++, --, -, +, &, ->*, /, %, <, <=, >, >=, `,`, (), ~, ^, |, &&, ||, *=, +=, -=),
# `??_<x>` (x = 0-9 A-Z: /=, %=, >>=, <<=, &=, |=, ^=, vftable, vbtable, vcall, typeof, guard, vbase dtor, the deleting destructors, the
# closures and iterators, new[], delete[], ...) and `??__<x>` (dynamic initialiser / atexit destructor of a static). RTTI records are
# read apart: `??_R0?AV<class>@@@8` (type descriptor), `??_R1...<class>@@8` (base class descriptor: its class is the last scope), `??_R2` /
# `??_R3` / `??_R4<class>@@...`. String literals (`??_C@`) and global operators (`??2@YAPAXI@Z`: no class) give no token, as before.
OPC = r'(?:__[A-Z]|_R[234]|_[0-9A-Z]|[0-9A-Z])'
def tokens(sym):   # strongdef_check.py's, plus (N1_TOOLS3) every enclosing class / namespace of a plain qualified name: a stand-in namespace
    #               (`??1CBaseClass@NFactory006ac910@@`) narrows the census to the rows that name it, not every row naming CBaseClass
    m = re.match(r'\?\?_R0\?A[UV](\w+(?:@\w+)*)@@', sym)
    if m: return [c for c in m.group(1).split('@') if c and not c.isdigit()]
    m = re.match(r'\?\?_R1', sym) and re.search(r'@([A-Za-z_]\w*)@@8$', sym)
    if m: return [m.group(1)]
    if sym.startswith(('??_C@', '??_R1')): return []
    m = re.match(r'\?\?' + OPC + r'(\w+(?:@\w+)*)@@', sym) or re.match(r'\?(\w+(?:@\w+)+)@@', sym)
    if m and '?$' not in m.group(1): return [c for c in m.group(1).split('@') if c and not c.isdigit()]
    m = re.match(r'\?\?' + OPC + r'(?:\?\$)?(\w+)@', sym)
    if m: return [m.group(1)]
    m = re.match(r'\?(\w+)@(?:\?\$)?(\w+)@', sym)
    if m: return [m.group(1), m.group(2)]
    m = re.match(r'\?(\w+)@@', sym) or re.match(r'\?\?\$(\w+)@', sym)
    return [m.group(1)] if m else []
bysrc = {}
for x, kv in ent.items(): bysrc.setdefault('rebuild/src/compiled/' + kv.get('Source', '-'), set()).add(x)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import namers as NM
namers = NM.Namers(bysrc)   # the rows whose source names a token, or includes a header that names it (namers.py; one pass over the tree)
# (N1_TOOLS5, advisor ruling on N1_K6O) An operator symbol (`??<x>` for x in OPTXT, and the compound assignments `??_0`..`??_6`) is
# narrowed after the class-token census: only rows whose preprocessed text DEFINES that operator (its spelling, a parameter list, an
# optional const, then a body) or whose own source spells it (a row-local model's declaration) can define or call a copy. A row that
# only calls a header-declared operator references an external symbol, which the census pairs already bind. `??4` (it can be
# compiler-generated: no text), `??0` / `??1` and the other `??_x` specials keep the class-token route unnarrowed.
OPTXT = {'2': 'new', '3': 'delete', '5': '>>', '6': '<<', '7': '!', '8': '==', '9': '!=', 'A': '[]', 'C': '->', 'D': '*', 'E': '++',
         'F': '--', 'G': '-', 'H': '+', 'I': '&', 'J': '->*', 'K': '/', 'L': '%', 'M': '<', 'N': '<=', 'O': '>', 'P': '>=', 'Q': ',',
         'R': '()', 'S': '~', 'T': '^', 'U': '|', 'V': '&&', 'W': '||', 'X': '*=', 'Y': '+=', 'Z': '-=', '_0': '/=', '_1': '%=',
         '_2': '>>=', '_3': '<<=', '_4': '&=', '_5': '|=', '_6': '^=', '_U': 'new[]', '_V': 'delete[]'}
def op_rx(sym):
    m = re.match(r'\?\?(_[0-6UV]|[2-9A-Z])', sym)
    if not m or m.group(1) == '4': return None
    c = m.group(1)
    op = r'[A-Za-z_][\w:<>,*& ]*' if c == 'B' else r'\s*'.join(re.escape(ch) for ch in OPTXT[c])
    sp = r'\boperator\s*' if c != 'B' else r'\boperator\s+'
    return (re.compile(sp + op + r'\s*\([^;{}]*\)\s*(?:const\s*)?(?:throw\s*\([^)]*\)\s*)?\{'),
            re.compile(sp + op + r'\s*\('))
STUB = os.path.join(os.environ.get('S', ''), 'stubinc_equiv'); os.makedirs(STUB, exist_ok=True); INC = os.path.abspath('rebuild/include')
PPT = {}; DEPS = {}
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import ppcache
PC = ppcache.Cache()   # rows whose sources, headers and flags are unchanged are not preprocessed again (ppcache.py)
def pptext(a, again=False):   # equiv_check.py's pp(): gcc cpp text of the source, whitespace collapsed, the tree path neutralised (memoised; `again`: read once more, nothing remembered)
    if a in PPT and not again: return PPT[a]
    f = 'rebuild/src/compiled/' + ent[a]['Source']
    args = ['cpp', '-P', '-nostdinc', '-undef', '-D_MSC_VER=1310', '-D_M_IX86=600', '-D_WIN32', '-x', 'c++', '-I', INC, '-idirafter', INC, '-idirafter', STUB, f]   # the stubs last: an old empty one must not hide a header (equiv_check.py, 2026-12-30)
    fd, dep = tempfile.mkstemp(suffix='.d'); os.close(fd); args += ['-MD', '-MF', dep]
    for _ in range(60):
        r = subprocess.run(args, capture_output=True, text=True, errors='replace'); m = re.search(r"fatal error: ([^:\n]+): No such file", r.stderr)
        if not m: break
        q = os.path.join(STUB, m.group(1).strip())
        if '..' in q: break
        os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'a').close()
    cwd = os.path.abspath('.') + os.sep; ds = [x[len(cwd):] if x.startswith(cwd) else x for x in ppcache.parse_deps(open(dep, errors='replace').read())]; os.unlink(dep)
    if again: return ' '.join(r.stdout.split()).replace(os.path.abspath('.'), 'TREE')
    DEPS[a] = sorted(set(ds)) if r.returncode == 0 and ds else None   # a failed preprocessing is never remembered
    PPT[a] = ' '.join(r.stdout.split()).replace(os.path.abspath('.'), 'TREE'); return PPT[a]
def fullkey(a, again=False):   # the cache key: the preprocessed text plus the catalog flags and the source path
    f = 'rebuild/src/compiled/' + ent[a]['Source']
    c = ent[a].get('Compiler', '')   # cc.py compiles a row with its catalog toolset (2026-12-19); '' keeps the earlier keys valid
    return hashlib.sha1((pptext(a, again) + '\n##FLAGS##\n' + ent[a].get('CompilerFlags', '') + '\n' + f + ('\n##TOOLSET##' + c if c else '')).encode()).hexdigest()
def ident(a): return ['cpp -P 1310 600 WIN32 v1', os.path.basename(STUB), ent[a]['Source'], ent[a].get('CompilerFlags', ''), ent[a].get('Compiler', '')]
RX = {}   # row -> {pattern: found}, for this run
def record(a): PC.save(a, dict(ident=ident(a), names=PC.fp, deps=[[d, PC.filesha(d)] for d in DEPS[a]], key=fullkey(a), rx=RX.get(a, {}))) if DEPS.get(a) else None
def found(a, rx):   # rx found in the row's preprocessed text
    r = PC.find(a, ident(a)) if a not in PPT else None
    if r and rx.pattern in r['rx']: PC.hits += 1; PC.used.append((a, r)); return r['rx'][rx.pattern]
    if r: RX.setdefault(a, {}).update(r['rx'])
    v = bool(rx.search(pptext(a))); RX.setdefault(a, {})[rx.pattern] = v; PC.misses += 1; record(a); return v
def raw(a):
    try: return open('rebuild/src/compiled/' + ent[a]['Source'], encoding='utf-8', errors='replace').read()
    except OSError: return ''
CACHE = os.environ.get('ORPHAN_CACHE') or os.path.join(os.environ.get('S', ''), 'orphan_cache'); os.makedirs(CACHE, exist_ok=True); KEEP = int(os.environ.get('ORPHAN_CACHE_KEEP', '2'))
# (2026-12-23) Text rules can miss a definer (a thin row, a name tokens() cannot read, a definition a macro spells), so every row whose symbol cache entry
# defines the name is a candidate too, whatever its text says; an entry of an older text only adds a row. String literals and `?A0x` names (unique to
# their unit) stay with the text rules.
def by_text_only(s): return s.startswith('??_C@') or '?A0x' in s
def cached_uses(syms):   # {'D' or 'U': {symbol: cache entries that define / reference it}}, one grep over the cache
    res = {'D': {}, 'U': {}}; pat = ''.join(f'D\t{s}\nU\t{s}\n' for s in syms if not by_text_only(s))
    if not pat: return res
    r = subprocess.run(['grep', '-raxsF', '--null', '-f', '-', CACHE], input=pat, capture_output=True, text=True, errors='replace')   # -s: a concurrent build may evict an entry
    for l in r.stdout.splitlines():
        f, _, d = l.partition('\0'); a = os.path.basename(f)[:8]
        if f.endswith('.tsv') and a in ent: res[d[0]].setdefault(d[2:], set()).add(os.path.basename(f))
    return res
def uses(a, s, rx):   # does the row's object define (or reference) the operator: read from its symbol cache entry when that is current, else from its preprocessed text
    r = PC.find(a, ident(a)) if a not in PPT and not by_text_only(s) else None
    e = f'{a}.{r["key"]}.tsv' if r else ''
    if not r or not os.path.exists(os.path.join(CACHE, e)): return found(a, rx)
    PC.hits += 1; PC.used.append((a, r)); return e in cached.get(s, ()) or e in cachedref.get(s, ())
# (2026-12-23) a `??` name tokens() cannot read (`??$?0...` / `??$?R...`: template members; `??M@YA_NABU<class>@@0@Z`: a global operator): the class names in
# it (after V / U / T / W4 / ?$), as far as the tree knows them; a unit that defines the symbol names them all.
def idents(sym):
    if not sym.startswith('??') or sym.startswith(('??_C@', '??_R')) or '?A0x' in sym: return []
    return [[p[m.end():] for m in re.finditer(r'\?\$|[VUT]|W4', p) if re.fullmatch(r'[A-Za-z_]\w{2,}', p[m.end():])] for p in sym.split('@')]
narrow = {}
cand = {}
namers.prime([x for s in gone for x in tokens(s)] + [x for s in gone if not tokens(s) for p in idents(s) for x in p])
u_ = cached_uses(gone); cached, cachedref = u_['D'], u_['U']; cacheonly = 0; blind = []
for s in gone:
    t = tokens(s) or sorted({k[0] for k in ([x for x in p if namers(x)] for p in idents(s)) if k}); c = set.intersection(*[namers(x) for x in t]) if t else set()
    if not t and not by_text_only(s): blind.append(s)
    rx = op_rx(s)
    if rx and c:
        with ThreadPoolExecutor(int(os.environ.get('ORPHAN_JOBS', '3'))) as ex:
            keep = [a for a, k in zip(sorted(c), ex.map(lambda a: bool(rx[1].search(raw(a)) or uses(a, s, rx[0])), sorted(c))) if k]
        narrow[s] = (len(c), len(keep)); c = set(keep)
    k = {x[:8] for x in cached.get(s, ())}; cacheonly += len(k - c - rows); c |= k
    c |= {w for w in hwit.get(s, ()) if w in ent}
    for a in c - rows: cand.setdefault(a, set()).add(s)
for s, (n0, n1) in sorted(narrow.items()): print(f'orphan check: operator {s}: {n0} class-token rows, {n1} define, reference or spell it (symbol cache, else preprocessed text)')
print(f'orphan check: {len(cand)} landed candidate objects')
if cacheonly: print(f'orphan check: {cacheonly} rows added by the symbol cache (it lists a definition the text rules do not show, or an older text had one)')
if blind: print(f'orphan check: {len(blind)} names no text rule can read, candidates from the symbol cache only: ' + ' '.join(blind[:5]))
book = {}
bp = 'rebuild/oracles/nohome_copies.tsv'
if os.path.exists(bp) and not symfile:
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
        for e in shape[8:].lower().split(','):   # a list: IDENTICAL to one of them (land_check.sh nohome_emitter)
            eo = os.path.join(out, 'orphan', f'emitter_{e}.obj')
            if not os.path.exists(eo) and not compile_row(e, eo): continue
            if subprocess.run([sys.executable, os.path.join(KD, 'comdat_cmp.py'), sym, obj, eo], capture_output=True).returncode == 0: return True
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
def ppkey(a):   # fullkey(a), remembered while the row's inputs are unchanged
    r = PC.find(a, ident(a)) if a not in PPT else None
    if r: PC.hits += 1; PC.used.append((a, r)); return r['key']
    k = fullkey(a); PC.misses += 1; record(a); return k
stat = {'hit': 0, 'compiled': 0, 'unit': 0}; CHANGED = []; STALE = []   # rows whose text changed while this run read them; rows with a wrong preprocessor record
THIN = re.compile(r'\s*#\s*include\s*"\.\./src/compiled/([^"]+)"\s*$'); LOCKS = {}
def unit(a):   # (2026-12-23) a thin row only includes another row's .cpp: with the same flags and toolset its object has that row's symbols (1,837 of 1,837 cached pairs)
    seen = {a}
    while True:
        l = [x for x in raw(a).splitlines() if x.strip() and not x.lstrip().startswith('//')]; m = THIN.match(l[0]) if len(l) == 1 else None
        b = min(bysrc.get('rebuild/src/compiled/' + m.group(1), ()), default=None) if m else None
        if not b or b in seen or any(ent[a].get(x, '') != ent[b].get(x, '') for x in ('CompilerFlags', 'Compiler')): return a
        a = b; seen.add(a)
def stale(a, k):   # the key came from a preprocessor record that still fits the files as they are now: the record is wrong, not the tree
    if a in PPT: return False
    PC.sha = {}; r = PC.find(a, ident(a)); return bool(r) and os.path.basename(k) == f'{a}.{r["key"]}.tsv'
def symbols(a):
    k = os.path.join(CACHE, f'{a}.{ppkey(a)}.tsv')
    if not os.path.exists(k):
        b = unit(a)
        with SERIAL: lk = LOCKS.setdefault(b, threading.Lock())
        with lk:   # one compile a unit: its other rows then read the entry
            if b == a: return read(a, k)
            d, u, o = read(b, os.path.join(CACHE, f'{b}.{ppkey(b)}.tsv'))
            if o and os.path.exists(o): os.remove(o)
            if d is not None: stat['unit'] += 1; return d, u, None
    return read(a, k)
def read(a, k):
    if os.path.exists(k):
        stat['hit'] += 1; q = [l.split('\t', 1) for l in open(k, encoding='utf-8').read().splitlines()]
        return {n for u, n in q if u == 'D'}, {n for u, n in q if u == 'U'}, None
    o = os.path.join(out, 'orphan', a + '.obj')
    if not compile_row(a, o): return None, None, None
    # (2026-12-26, account C) the entry's names must belong to the text its key was made from: a tree that another run changed or cleaned in between gave 0x0096AF60 the
    # names of its old text under the key of the new one, and such an entry can hide an orphan. So the text is read again after the compile, from the files.
    if os.path.basename(k) != f'{a}.{fullkey(a, True)}.tsv': (STALE if stale(a, k) else CHANGED).append(a); return None, None, None
    stat['compiled'] += 1; _, ys = coff(o)
    d = {y['name'] for y in ys.values() if y['sec'] > 0 and y['cls'] in (2, 3)}; u = {y['name'] for y in ys.values() if y['sec'] == 0 and y['cls'] == 2}
    tmp = '%s.%d.tmp' % (k, os.getpid())   # (PLAN5) per-process tmp name: two concurrent builds share orphan_cache
    open(tmp, 'w', encoding='utf-8').write(''.join(f'D\t{n}\n' for n in sorted(d)) + ''.join(f'U\t{n}\n' for n in sorted(u))); os.replace(tmp, k)
    old = sorted((x for x in os.listdir(CACHE) if x.startswith(a + '.') and x.endswith('.tsv')), key=lambda x: _mtime(os.path.join(CACHE, x)))
    for x in old[:-KEEP]:   # the cache keeps the newest KEEP texts of a row (the tip's and the one before it), so it stays about one entry a row
        try: os.remove(os.path.join(CACHE, x))
        except OSError: pass
    return d, u, o
def _mtime(p):   # (PLAN5) a concurrent build may evict the entry between listdir and stat
    try: return os.path.getmtime(p)
    except OSError: return 0
def one(a):
    if CHANGED or STALE: return []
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
if CHANGED or STALE:   # no verdict from such a run, and no result of an earlier one
    if os.path.exists(os.path.join(out, 'ORPHANS.tsv')): os.remove(os.path.join(out, 'ORPHANS.tsv'))
    if STALE: sys.exit('orphan check: STALE preprocessor record for ' + ' '.join(STALE) + '; remove ' + ' '.join(os.path.join(PC.d, a + '.json') for a in STALE) + ' and report it')
    sys.exit('orphan check: the tree CHANGED while it was read (' + ' '.join(CHANGED) + '): nothing written to the symbol cache for it; run again when no other run uses this tree')
smp = random.sample(PC.used, min(len(PC.used), int(os.environ.get('PPCACHE_VERIFY', '25'))))
def wrong(x):   # a used record against a fresh preprocessing
    a, r = x; pptext(a); return a if fullkey(a) != r['key'] or any(bool(re.search(p, PPT[a])) != v for p, v in r['rx'].items()) else None
with ThreadPoolExecutor(int(os.environ.get('ORPHAN_JOBS', '3'))) as ex: wr = [a for a in ex.map(wrong, smp) if a]
print(f'orphan check: preprocessor cache {PC.hits} hits, {PC.misses} preprocessed, {len(smp)} hits repeated in full, {len(wr)} differ')
if wr: sys.exit('orphan check: STALE preprocessor cache for ' + ' '.join(wr) + f'; remove {PC.d} and report it')
with open(os.path.join(out, 'ORPHANS.tsv'), 'w') as f:
    f.write('symbol\trow\tuse\tverdict\n'); [f.write('\t'.join(x) + '\n') for x in sorted(allres)]
bad = [x for x in allres if not x[3].startswith('booked addr') and not x[3].startswith('booked emitter')]
print(f'orphan check: symbol cache {stat["hit"]} hits ({stat["unit"]} of them thin rows read from their unit), {stat["compiled"]} compiled ({CACHE})')
for s in gone: print(f'  {s}: {sum(1 for x in allres if x[0] == s)} landed objects define or reference it, {sum(1 for x in bad if x[0] == s)} not cleared')
sys.exit(1 if bad and not symfile else 0)
