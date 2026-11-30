"""NF502 copy of HP6 gen_madeup.py with the scope route: NAMESPACED_CLASS no longer a hold; the header must declare the class
inside its namespace (NS_NOT_IN_HEADER otherwise) and the definition is spelled NS::Real::member."""
#!/usr/bin/env python3
"""gen_madeup.py <addrs.txt> <outdir> <verdicts.tsv>: HP6 item 1 (RHP5-7), the class-agnostic made-up-class row generator. It
generalises HP5's gen_cscriptthing.py (one class, one forwarding shape) to any class whose shared header already declares the member.

Input: NF498 SCREEN_BE self_madeup / class_move addresses. For each address, with no hand edit:
  0. Screens: DONE_AT_HEAD (the row's Leaf already is the PDB spelling), T3_LINE (named in a T3 line's address or unit column),
     LOCK_HELD (another agent's lock), identity: the PDB target in BOTH Ego_r and FableWin name sets (ID_NOT_BOTH_PDB); stream B
     also needs the real class's own vftable to list the address, other classes only at the same slot (inherited, R490-4)
     (ID_RTTI_SLOT, rebuild/manifest/rtti-vtables-full.tsv).
  1. Real class and member from the PDB spelling (SCREEN_BE target_symbol); the stand-in self class K and member from self_spelling.
  2. The shared header that declares the member inside `class|struct <Real> {` (engine/ first, never _quarantine/), and the
     preprocessor condition of that declaration line (#ifdef / #if defined(..) || .. / #ifndef / #else / #elif), ignoring the guard.
  3. Shape check on the landed row (HEAD working tree):
       - the row includes that header (by its include path);
       - K is a local stand-in subclass `struct|class K : [public] <Real> { ... };` that declares only member functions (no data),
         or K == <Real> where the row already defines on the header class (then only the macro opt-in is added);
       - after the edit, K is named nowhere else in the row (else STANDIN_USED);
       - the row defines exactly one `K::<member>(`;
       - the definition's parameter types, cv and return type equal the header declaration's (names, `class` keywords and
         whitespace ignored) (else SIG_MISMATCH);
       - the PDB access letter matches the declaration: U/M/E needs `virtual`, Q/I/A a non-virtual one (else VIRTUAL_MISMATCH);
       - no macro the declaration needs undefined is defined by the row (else BRANCH_CONFLICT); among several matching
         declarations (one per #if branch) the one needing the fewest new opt-in macros wins, a tie is AMBIGUOUS_DECL.
       - Retry pass (4th argument, an earlier precheck log): a header's own `#error ... define FABLE_RETAIL_X before including it`
         adds X to the row's opt-ins (nothing else changes).
  4. The new row, in the class's landed form (the landed agree_pdb rows of the class: the opt-in macro(s) `#define`d above the first
     #include, the member defined on the real class): K's declaration removed, `K::<member>(` -> `<Real>::<member>(`, the
     `// Leaf:` line set to the PDB spelling, and a provenance comment. The body is never edited.
Outputs <outdir>/<addr>.cpp for each OK row and one verdict line per address (address, verdict, reason, class, header, macros).
The compile and every gate after it decide; this tool only writes. Repo root, python3 -I -B. Reads the repo, writes only <outdir>."""
import sys, os, re, csv
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
addrs = open(argv[0]).read().split(); out = argv[1]; vout = argv[2]; os.makedirs(out, exist_ok=True)
# Retry pass (optional 4th argument, a precheck log of an earlier run): a row whose compile stopped on a shared header's own
# `#error ... define FABLE_RETAIL_X before including it` gets X defined too (the header's stated prerequisite; nothing else changes).
PREREQ = {}
if len(argv) > 3:
    for l in open(argv[3]):
        m = re.match(r'FAIL \S*/([0-9a-f]{8})\.cpp .*define (FABLE_\w+) before including it', l)
        if m: PREREQ.setdefault(m.group(1), []).append(m.group(2))
ent = ns.landed_rows()
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
T3 = set()
for l in open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    for col in f[1:3]:
        T3 |= {x.lower() for x in re.findall(r'(?:0x)?([0-9A-Fa-f]{8})\b', col)}
LOCKS = os.environ['S'] + '/w22/nflocks'
def lock_owner(a):
    try: return open(f'{LOCKS}/{a}/owner').read().strip()
    except OSError: return 'released'
PDBN = [set(l.rstrip('\n').split('\t')[1] for l in open(f'ghidra_out/{n}_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
        for n in ('egor', 'fablewin')]
RTTI = {}
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    RTTI.setdefault(r['func_va'].lower(), []).append(r)
def access_letter(sym):
    m = re.search(r'@@([A-Z])[A-Z]{1,2}', sym) if not sym.startswith('??') else re.search(r'@@([A-Z])', sym)
    return m.group(1) if m else ''
BUILTIN = {'int', 'long', 'char', 'short', 'unsigned', 'signed', 'float', 'double', 'bool', 'void', '__int64', 'const', 'volatile', 'wchar_t'}

def parse_pdb(sym):
    if sym.startswith('??0') or sym.startswith('??1'):
        m = re.match(r'\?\?[01](\w+?)@(\w*?)@?@', sym); c = m.group(1) if m else None
        return (c, (c if sym[2] == '0' else '~' + c), m.group(2) if m else '') if c else (None, None, None)
    if sym.startswith('??'): return (None, None, None)
    m = re.match(r'\?(\w+)@(\w+?)@(?:(\w+?)@)?@', sym)
    return (m.group(2), m.group(1), m.group(3) or '') if m else (None, None, None)

def parse_self(sym):
    if sym.startswith('??'): return (None, None)
    m = re.match(r'\?(\w+)@(\w+?)@@', sym)
    return (m.group(2), m.group(1)) if m else (None, None)

def body_of(t, start):
    i = t.index('{', start) + 1; d = 1
    while i < len(t) and d:
        if t[i] == '{': d += 1
        elif t[i] == '}': d -= 1
        i += 1
    return i

def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)
    return re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)

def norm_params(p):
    p = re.sub(r'\b(class|struct|enum)\s+', '', p).strip()
    if p in ('', 'void'): return []
    res = []; depth = 0; cur = ''
    for ch in p:
        if ch in '<(': depth += 1
        if ch in '>)': depth -= 1
        if ch == ',' and depth == 0: res.append(cur); cur = ''; continue
        cur += ch
    res.append(cur); outp = []
    for q in res:
        q = q.split('=')[0].strip()
        toks = re.findall(r'\w+|[*&<>:,()\[\]]', q)
        if len(toks) > 1 and re.match(r'^[A-Za-z_]\w*$', toks[-1]) and toks[-1] not in BUILTIN and toks[-2] not in ('::',):
            toks = toks[:-1]
        outp.append(' '.join(toks))
    return outp

def norm_ret(r):
    r = re.sub(r'\b(class|struct|enum|virtual|static|inline|FABLE_\w+|__declspec\(\w+\))\s*', '', r)
    return ' '.join(re.findall(r'\w+|[*&<>:,]', r))

HDR = {}
def header_decls(path, cls, mem):
    """[(line_no, ret, params, const, cond)] for each declaration of mem inside a `class|struct cls {` body of header path."""
    if path not in HDR: HDR[path] = open(path, encoding='utf-8', errors='replace').read()
    t = HDR[path]; tc = strip_comments(t); lines = tc.split('\n')
    # condition stack per line
    conds = []; stack = []; guard = None
    for i, l in enumerate(lines):
        s = l.strip()
        m = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', s)
        if m:
            k, rest = m.group(1), m.group(2).strip()
            if k == 'ifndef' and guard is None and i + 1 < len(lines) and re.match(r'#\s*define\s+' + re.escape(rest) + r'\b', lines[i + 1].strip()):
                guard = rest; stack.append(('guard', None)); conds.append(list(stack)); continue
            if k == 'ifdef': stack.append(('def', [rest]))
            elif k == 'ifndef': stack.append(('ndef', [rest]))
            elif k == 'if':
                ms = re.findall(r'defined\s*\(?\s*(\w+)\s*\)?', rest)
                stack.append(('def', ms) if ms and '!' not in rest and '&&' not in rest else ('complex', [rest]))
            elif k in ('elif', 'else'):
                if stack:
                    kind, ms = stack.pop()
                    stack.append(('ndef', ms) if (k == 'else' and kind == 'def' and len(ms) == 1) else ('def', ms) if (k == 'else' and kind == 'ndef') else ('complex', ms))
            elif k == 'endif':
                if stack: stack.pop()
        conds.append(list(stack))
    res = []
    for m in re.finditer(r'^\s*(?:class|struct)\s+(?:FABLE_\w+\s+)?' + re.escape(cls) + r'\s*(?::[^;{]*)?\{', tc, re.M):
        end = body_of(tc, m.start()); b0 = m.end()
        for d in re.finditer(r'(?:^|[;{}:\n])\s*((?:virtual\s+|static\s+|inline\s+|FABLE_\w+\s+)*[\w:<>,\s\*&]*?)\b' + re.escape(mem.lstrip('~')) + r'\s*\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*(const)?\s*(?:=\s*0\s*)?[;{]', tc[b0:end]):
            ln = tc[:b0 + d.start(1)].count('\n')
            ret = d.group(1)
            if mem.startswith('~'):
                if not ret.rstrip().endswith('~'): continue
                ret = ''
            res.append((ln, norm_ret(ret), norm_params(d.group(2)), bool(d.group(3)), conds[ln] if ln < len(conds) else [], 'virtual' in d.group(1)))
    return res

def find_header(cls):
    hs = []
    for dp, dn, fn in os.walk('rebuild/include'):
        if '_quarantine' in dp: continue
        for f in fn:
            if f.endswith('.h'):
                p = os.path.join(dp, f)
                if f == cls + '.h': hs.insert(0, p)
    return hs

vrows = []
def verdict(a, v, why, cls='-', hdr='-', macros='-'):
    vrows.append((a, v, why, cls, hdr, macros)); print(a, v, why, cls, hdr, macros)

for a in addrs:
    s = scr.get(a); e = ent.get(a)
    if not s: verdict(a, 'HOLD', 'NOT_IN_SCREEN'); continue
    if not e: verdict(a, 'HOLD', 'NOT_LANDED'); continue
    if re.search(r'^//\s*Leaf:\s*' + re.escape(s['target_symbol']) + r'\s*$', open('rebuild/src/compiled/' + e['Source'], encoding='utf-8').read(), re.M):
        verdict(a, 'SKIP', 'DONE_AT_HEAD'); continue
    if a in T3: verdict(a, 'HOLD', 'T3_LINE'); continue
    if lock_owner(a) not in ('released', 'NF516'): verdict(a, 'HOLD', 'LOCK_HELD:' + lock_owner(a)); continue
    real, mem, nsp = parse_pdb(s['target_symbol']); K, kmem = parse_self(s['self_spelling'])
    if not real or not K: verdict(a, 'HOLD', 'SPECIAL_SYMBOL'); continue
    # NF502 scope route (R499-5): a namespaced real class is taken when its header declares the class inside `namespace <nsp>`
    if not all(s['target_symbol'] in P for P in PDBN): verdict(a, 'HOLD', 'ID_NOT_BOTH_PDB', real); continue
    if s['stream'] == 'B':
        rr = RTTI.get(a, [])
        # R490-4: the real class's own vftable lists the address; other classes listing it at the same slot inherit it
        own = [x for x in rr if x['class'] == real]
        if not own or len({x['slot'] for x in rr}) != 1:
            verdict(a, 'HOLD', 'ID_RTTI_SLOT', real, '-', ';'.join(f"{x['class']}:{x['slot']}:{x['n_slots_of_func']}" for x in rr) or 'none'); continue
    hs = find_header(real)
    if not hs: verdict(a, 'HOLD', 'NO_HEADER', real); continue
    hp = hs[0]; inc = hp.replace('rebuild/include/', '')
    if nsp and not re.search(r'namespace\s+' + nsp + r'\s*\{[^}]*?\b(?:class|struct)\s+' + re.escape(real) + r'\b', open(hp, encoding='utf-8', errors='replace').read(), re.S):
        verdict(a, 'HOLD', 'NS_NOT_IN_HEADER', real, inc); continue
    decls = header_decls(hp, real, mem)
    if not decls: verdict(a, 'HOLD', 'NOT_DECLARED', real, inc); continue
    src = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8').read(); sc = strip_comments(src)
    if not re.search(r'#\s*include\s*"' + re.escape(inc) + '"', src): verdict(a, 'HOLD', 'HEADER_NOT_INCLUDED', real, inc); continue
    defs = list(re.finditer(r'^([^\n;{}#]*?)\b' + re.escape(K) + r'::' + re.escape(kmem) + r'\s*\(', sc, re.M))
    if len(defs) != 1: verdict(a, 'HOLD', f'SELF_DEFS_{len(defs)}', real, inc); continue
    dm = defs[0]
    pe = sc.index(')', dm.end())
    # balanced close paren for the parameter list
    i = dm.end(); dpt = 1
    while dpt:
        if sc[i] == '(': dpt += 1
        elif sc[i] == ')': dpt -= 1
        i += 1
    rparams = norm_params(sc[dm.end():i - 1]); after = sc[i:i + 40]; rconst = bool(re.match(r'\s*const\b', after))
    rret = norm_ret(dm.group(1))
    newsrc = src; standin = ''
    if K != real:
        km = re.search(r'^[ \t]*(?:struct|class)\s+' + re.escape(K) + r'\s*:\s*(?:public\s+)?' + re.escape(real) + r'\s*\{', sc, re.M)
        if not km: verdict(a, 'HOLD', 'STANDIN_NOT_SUBCLASS', real, inc); continue
        kend = body_of(sc, km.start())
        semi = re.match(r'\s*;', sc[kend:])
        if not semi: verdict(a, 'HOLD', 'STANDIN_NOT_SUBCLASS', real, inc); continue
        kbody = sc[km.end():kend - 1]
        # only member function declarations (no data members, no bodies)
        items = [x.strip() for x in re.sub(r'\b(public|private|protected)\s*:', '', kbody).split(';') if x.strip()]
        if any('(' not in x or '{' in x for x in items): verdict(a, 'HOLD', 'STANDIN_HAS_DATA', real, inc); continue
        if len(items) != 1 or not re.search(r'\b' + re.escape(kmem) + r'\s*\(', items[0]):
            verdict(a, 'HOLD', 'STANDIN_HAS_OTHER_MEMBERS', real, inc); continue
        kstop = kend + semi.end()
        # take the whole line(s) of the stand-in declaration; keep any trailing comment on the line
        ls = src.rfind('\n', 0, km.start()) + 1; le = src.find('\n', kstop); le = len(src) if le < 0 else le
        tail = src[kstop:le]
        if tail.strip() and not tail.strip().startswith('//'): verdict(a, 'HOLD', 'STANDIN_LINE_SHARED', real, inc); continue
        standin = ' '.join(src[ls:kstop].split())
        newsrc = src[:ls] + src[le + 1:]
        if re.search(r'\b' + re.escape(K) + r'\b', strip_comments(newsrc).replace(K + '::' + kmem, '')):
            verdict(a, 'HOLD', 'STANDIN_USED', real, inc); continue
    if kmem != mem.lstrip('~') and K == real: verdict(a, 'HOLD', 'MEMBER_RENAME_SAME_CLASS', real, inc); continue
    match = [d for d in decls if d[2] == rparams and d[3] == rconst and (d[1] == rret or mem.startswith('~') or mem == real)]
    want_virt = access_letter(s['target_symbol']) in ('U', 'M', 'E')
    vmatch = [d for d in match if d[5] == want_virt]
    if match and not vmatch: verdict(a, 'HOLD', 'VIRTUAL_MISMATCH', real, inc); continue
    match = vmatch
    if not match:
        verdict(a, 'HOLD', 'SIG_MISMATCH', real, inc, f"row={rret}({','.join(rparams)}){'c' if rconst else ''} hdr=" +
                '|'.join(f"{d[1]}({','.join(d[2])}){'c' if d[3] else ''}" for d in decls)); continue
    def plan(d):
        need, forbid, bad = [], [], ''
        for kind, ms in d[4]:
            if kind == 'guard': continue
            if kind == 'def': need.append(ms[0])
            elif kind == 'ndef': forbid.extend(ms)
            else: bad = 'COMPLEX_CONDITION'
        if not bad and any(re.search(r'#\s*define\s+' + f + r'\b', newsrc) for f in forbid): bad = 'BRANCH_CONFLICT'
        add = [m for m in need + PREREQ.get(a, []) if not re.search(r'#\s*define\s+' + m + r'\b', newsrc)]
        return bad, need + PREREQ.get(a, []), add
    plans = [(plan(d), d) for d in match]
    ok = sorted([(len(p[2]), i) for i, (p, d) in enumerate(plans) if not p[0]])
    if not ok: verdict(a, 'HOLD', plans[0][0][0], real, inc); continue
    if len(ok) > 1 and ok[0][0] == ok[1][0]: verdict(a, 'HOLD', 'AMBIGUOUS_DECL', real, inc); continue
    (bad, need, add), (ln, _, _, _, cond, virt) = plans[ok[0][1]]
    # respell the definition (the only edit to code)
    pat = re.compile(r'\b' + re.escape(K) + r'::' + re.escape(kmem) + r'(\s*\()')
    newsrc, nsub = pat.subn((nsp + '::' if nsp else '') + real + '::' + mem.lstrip('~') + r'\1', newsrc, count=1)
    if nsub != 1: verdict(a, 'HOLD', 'RESPELL_FAILED', real, inc); continue
    lines = newsrc.split('\n')
    # opt-in macros above the first #include
    fi = next(i for i, l in enumerate(lines) if re.match(r'\s*#\s*include\b', l))
    note = [f"// Header port (NF502 scope route over HP6 gen_madeup, 2026-11-29; RHP5-7 package {'3' if s['stream'] == 'B' else '9'} {s['screen']}, gen_madeup.py): defined on the real class of",
            f"//   {inc} (declaration line {ln + 1}{', virtual' if virt else ''}{', opt-in ' + ' + '.join(need) if need else ''}), the Ego_r.pdb / FableWin.pdb spelling.",
            f"//   Was {s['self_spelling']}" + (f" (the local stand-in `{standin[:60]}{'...' if len(standin) > 60 else ''}`)." if standin else '.'),
            "//   Body unchanged."]
    lf = [i for i, l in enumerate(lines) if re.match(r'^//\s*Leaf:', l)]
    if lf: lines[lf[0]] = '// Leaf: ' + s['target_symbol']
    ins = ([] if lf else ['// Leaf: ' + s['target_symbol']]) + note + ['#define ' + m for m in add]
    lines[fi:fi] = ins
    open(f'{out}/{a}.cpp', 'w', encoding='utf-8').write('\n'.join(lines))
    verdict(a, 'OK', 'virtual' if virt else 'nonvirtual', real, inc, ','.join(need) or '-')
with open(vout, 'w') as o:
    o.write('address\tverdict\treason\tclass\theader\tmacros\n'); [o.write('\t'.join(x) + '\n') for x in vrows]
