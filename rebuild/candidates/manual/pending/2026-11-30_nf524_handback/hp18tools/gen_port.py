#!/usr/bin/env python3
"""gen_port.py <addrs.txt> <outdir> <verdicts.tsv> [<precheck log>]: HP7 item 2, the local-model port generator (extends HP6's
gen_madeup.py, whose screens and header parsing it shares, to the HEADER_NOT_INCLUDED sub-shape: the row models the class locally).
For each address, with no hand edit:
  0. gen_madeup's screens (T3_LINE, LOCK_HELD, SPECIAL_SYMBOL, NAMESPACED_CLASS, ID_NOT_BOTH_PDB, NO_HEADER, NOT_DECLARED) and
     HEADER_ALREADY_INCLUDED / K_IS_REAL (those are gen_madeup's rows).
  1. The stand-in K (from the old self spelling) must be one local `struct|class K { ... };` with no base and no virtual, the
     self defined once out of line as `K::m(`, K named nowhere else, no other K member used (STANDIN_* reasons).
  2. The header declaration: same arity, the PDB const and virtual letters, one signature (SIG_ARITY_OR_CV / AMBIGUOUS_DECL); a
     pointer <-> reference change on a parameter the body uses holds (SIG_PTR_REF); the branch's opt-in macros (gen_madeup's rule).
  3. Layouts from clang's record-layout dump: K from the HEAD row (HEAD tree), the real class from a probe TU that defines the opt-ins
     and includes only the header (new tree; HEADER_ALONE_FAILS when that probe does not compile). Every K field the body names is
     mapped to the real member at the same offset and size (scalar / pointer: the deepest scalar; array / record: the same kind),
     else FIELD_NO_EXACT_MAP. No offset moves: the bytes are the row's own.
  4. The edit: K's declaration lines (and a `#pragma pack(push,1)` / `pop` pair around only it) -> `#include "<header>"`; the
     definition -> `<hdr ret> Real::m(<hdr param types> <row names>) [const]`; the body with each mapped field respelled and K -> Real;
     the Leaf line set to the PDB spelling; opt-in macros above the first include; a provenance comment.
HP7_HDR_ROOT / HP7_INC_NEW (both default: the repo's rebuild/include / work/inc_new) point the header reading and the new-tree
compile checks at a sandbox include tree (item 3: the add-only declaration tree).
The compile and every gate after it decide; this tool only writes. Repo root, lane env (S), python3 -I -B. Reads the repo."""
import sys, os, re, csv
W7 = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524'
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
    for dp, dn, fn in os.walk(os.environ.get('HP7_HDR_ROOT', 'rebuild/include')):
        if '_quarantine' in dp: continue
        for f in fn:
            if f.endswith('.h'):
                p = os.path.join(dp, f)
                if f == cls + '.h': hs.insert(0, p)
    return hs

vrows = []
def verdict(a, v, why, cls='-', hdr='-', macros='-'):
    vrows.append((a, v, why, cls, hdr, macros)); print(a, v, why, cls, hdr, macros)
# ---- HP7 item 2: the port step (local model -> shared header) ----
import subprocess, json
INC_HEAD = os.environ.get('HP7_INC_HEAD', W7 + '/work/inc_head')
INC_NEW = os.environ.get('HP7_INC_NEW', W7 + '/work/inc_new')
CL = ['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
      '-w', '-Xclang', '-fno-wchar', '-isystem', os.environ['S'] + '/wine/vc71/include', '-fsyntax-only', '-Xclang', '-fdump-record-layouts-complete']
SCAL = {'char': 1, 'signed char': 1, 'unsigned char': 1, '_Bool': 1, 'bool': 1, 'short': 1 * 2, 'unsigned short': 2, 'wchar_t': 2,
        'int': 4, 'unsigned int': 4, 'long': 4, 'unsigned long': 4, 'float': 4, 'double': 8, 'long long': 8, 'unsigned long long': 8,
        '__int64': 8, 'unsigned __int64': 8}
def layouts(path, inc):
    """{record name: (sizeof, [(depth, offset, type, name, is_base)])} from clang's record layout dump of one TU."""
    r = subprocess.run(CL + ['-I' + inc, '-idirafter', '/home/user/FableDecomp/rebuild/include', path], capture_output=True, text=True, errors='replace')
    if 'frontend command failed' in r.stderr:   # clang's -complete dump can crash: fall back to the computed-layouts dump
        r = subprocess.run(CL[:-1] + ['-fdump-record-layouts', '-I' + inc, '-idirafter', '/home/user/FableDecomp/rebuild/include', path],
                           capture_output=True, text=True, errors='replace')
    out = {}; cur = None; err = [l for l in r.stderr.split('\n') if ' error: ' in l]
    for l in r.stdout.split('\n') + r.stderr.split('\n'):
        if l.startswith('*** Dumping AST Record Layout'): cur = None; continue
        m = re.match(r'^\s*(\d+)(?::\d+-\d+)? \| (\s*)(.*)$', l)
        if m:
            off, ind, rest = int(m.group(1)), len(m.group(2)), m.group(3)
            if cur is None:
                nm = re.sub(r'\s*\(empty\)$', '', re.sub(r'^(class|struct|union)\s+', '', rest).strip()); cur = [nm, 0, []]; out[nm] = cur; continue
            base = rest.endswith('(base)') or rest.endswith('(primary base)') or rest.endswith('(virtual base)')
            if base: rest = re.sub(r'\s*\((primary |virtual )?base\)$', '', rest)
            bf = ':' in l.split('|')[0]
            if rest.startswith('('): cur[2].append((ind // 2, off, 'vptr', '', False, False)); continue
            mm = re.match(r'^(.*\S)\s+(\w+)$', rest) if not base else None
            typ, name = (mm.group(1), mm.group(2)) if mm else (rest.strip(), '')
            cur[2].append((ind // 2, off, typ, name, base, bf)); continue
        m = re.match(r'^\s*\| \[sizeof=(\d+)', l)
        if m and cur is not None: cur[1] = int(m.group(1))
    return out, err
DEFS = None
def type_home(name):
    """The shared header that defines class / struct / enum <name> (engine/<name>.h first, then fable_string.h), or None."""
    global DEFS
    if DEFS is None:
        DEFS = {}
        for dp, dn, fn in os.walk(INC_NEW):
            if '_quarantine' in dp or '/candidates' in dp: continue
            for f in fn:
                if not f.endswith('.h'): continue
                pth = os.path.join(dp, f); rel = os.path.relpath(pth, INC_NEW)
                for m in re.finditer(r'^\s*(?:class|struct|enum)\s+(?:FABLE_\w+\s+)?(\w+)\b[^;\n]*(?:\{|$)', open(pth, encoding='utf-8', errors='replace').read(), re.M):
                    DEFS.setdefault(m.group(1), []).append(rel)
    hs = DEFS.get(name, [])
    for pref in (f'engine/{name}.h', 'fable_string.h'):
        if pref in hs: return pref
    return hs[0] if len(hs) == 1 else None
def tsize(typ, L):
    t = re.sub(r'\b(const|volatile)\s+', '', typ).strip()
    if t.endswith('*') or t.endswith('&') or '(*)' in t: return 4
    m = re.match(r'^(.*)\[(\d+)\]$', t)
    if m:
        e = tsize(m.group(1), L); return e * int(m.group(2)) if e else None
    if t in SCAL: return SCAL[t]
    if t.startswith('enum '): return 4
    k = re.sub(r'^(class|struct|union)\s+', '', t)
    return L[k][1] if k in L else None
def flat(rec, L):
    """[(path, offset, size, kind)] every member of rec, nested paths dotted (base members by bare name)."""
    res = []; stack = []
    for d, off, typ, name, base, bf in L[rec][2]:
        while stack and stack[-1][0] >= d: stack.pop()
        if typ == 'vptr': continue
        prefix = [s[1] for s in stack if s[1]]
        path = '.'.join(prefix + [name]) if name else ''
        sz = tsize(typ, L); t0 = re.sub(r'\b(const|volatile)\s+', '', typ).strip()
        kind = 'bitfield' if bf else 'ptr' if (t0.endswith('*') or t0.endswith('&')) else 'array' if t0.endswith(']') else 'scalar' if (t0 in SCAL or t0.startswith('enum ')) else 'record'
        if not base and name: res.append((path, off, sz, kind, typ))
        stack.append((d, '' if base else name))
    return res
def kfields(K, L):
    """K's own (direct and base) named data members: {name: (offset, size, kind, type)}."""
    res = {}
    for path, off, sz, kind, typ in flat(K, L):
        if '.' in path: continue
        res[path] = (off, sz, kind, typ)
    return res
def map_field(off, sz, kind, RF):
    c = [x for x in RF if x[1] == off and x[2] == sz]
    if kind in ('scalar', 'ptr'):
        c = [x for x in c if x[3] in ('scalar', 'ptr')]
        if c: return max(c, key=lambda x: x[0].count('.'))[0]
        return None
    c = [x for x in c if x[3] == kind]
    return min(c, key=lambda x: x[0].count('.'))[0] if c else None

def ptype_key(x):
    """a parameter type for comparison: elaborated keywords and spaces dropped, `const T &` == `T const &`, no parameter name."""
    x = re.sub(r'\b(class|struct|enum|union)\s+', '', x).replace('__ptr64', '').strip()
    toks = re.findall(r'\w+|[*&<>:,()\[\]]', x)
    if toks and toks[0] == 'const':
        i = 1
        while i < len(toks) and toks[i] not in ('*', '&'): i += 1
        toks = toks[1:i] + ['const'] + toks[i:]
    if len(toks) > 1 and re.match(r'[A-Za-z_]\w*$', toks[-1]) and toks[-1] not in BUILTIN and len([w for w in toks if re.match(r'\w', w) and w != 'const']) > 1:
        toks = toks[:-1]   # a trailing parameter name
    return ' '.join(toks)
def pdb_param_types(sym):
    import subprocess
    r = subprocess.run(['llvm-undname', sym], capture_output=True, text=True); d = (r.stdout.strip().split('\n') or [''])[-1]
    m = re.search(r'\((.*)\)\s*(?:const)?\s*$', d)
    if not m: return None
    p = m.group(1).strip()
    if p in ('', 'void'): return ()
    res, depth, cur = [], 0, ''
    for ch in p:
        if ch in '<(': depth += 1
        if ch in '>)': depth -= 1
        if ch == ',' and depth == 0: res.append(cur); cur = ''; continue
        cur += ch
    res.append(cur)
    return tuple(ptype_key(x) for x in res)

def port_row(a, s, e, real, mem, K, kmem, hp, inc, decls):
    """The ported text, or (None, reason)."""
    src = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8').read(); sc = strip_comments(src)
    km = list(re.finditer(r'^[ \t]*(?:struct|class)\s+' + re.escape(K) + r'\b\s*(?::\s*([^{;]*))?\{', sc, re.M))
    if len(km) != 1: return None, 'STANDIN_NOT_FOUND' if not km else 'STANDIN_TWICE'
    km = km[0]
    kend = body_of(sc, km.start()); semi = re.match(r'\s*;', sc[kend:])
    if not semi: return None, 'STANDIN_SHAPE'
    kstop = kend + semi.end(); kbody = sc[km.end():kend - 1]
    # member functions K declares other than kmem: hold if any is used or defined
    others = [m.group(1) for m in re.finditer(r'(\w+)\s*\([^;{]*\)\s*(?:const)?\s*(?:=\s*0)?\s*[;{]', kbody) if m.group(1) != kmem]
    kvirt = 'virtual' in kbody
    # the definition of K::kmem (out of line, or in-class)
    defs = list(re.finditer(r'^([^\n;{}#]*?)\b' + re.escape(K) + r'::' + re.escape(kmem) + r'\s*\(', sc, re.M))
    inclass = None
    if len(defs) != 1:
        if defs: return None, f'SELF_DEFS_{len(defs)}'
        inclass = re.search(r'(?:^|[;{}\n])\s*([^;{}\n]*?)\b' + re.escape(kmem) + r'\s*\(', kbody)
        return None, 'INCLASS_DEF'
    dm = defs[0]; i = dm.end(); dpt = 1
    while dpt:
        if sc[i] == '(': dpt += 1
        elif sc[i] == ')': dpt -= 1
        i += 1
    plist = sc[dm.end():i - 1]; rconst = bool(re.match(r'\s*const\b', sc[i:i + 20]))
    bstart = sc.index('{', i); bend = body_of(sc, bstart); body = src[bstart:bend]; bodyc = sc[bstart:bend]
    for o in others:
        if re.search(r'\b' + re.escape(o) + r'\s*\(', bodyc) or re.search(r'\b' + re.escape(K) + r'::' + re.escape(o) + r'\b', sc): return None, 'STANDIN_OTHER_MEMBER_USED'
    rest = sc[:km.start()] + sc[kstop:dm.start()] + sc[bend:]
    if re.search(r'\b' + re.escape(K) + r'\b', rest): return None, 'STANDIN_USED'
    # params: names from the row, types from the header declaration
    rps = [p.strip() for p in re.split(r',(?![^<]*>)', plist) if p.strip() and p.strip() != 'void']
    names = []
    for k, p in enumerate(rps):
        mm = re.search(r'([A-Za-z_]\w*)\s*(?:\[\s*\])?$', p.split('=')[0].strip())
        n = mm.group(1) if mm and mm.group(1) not in BUILTIN and len(re.findall(r'\w+', p)) > 1 else f'arg{k}'
        names.append(n)
    want_virt = access_letter(s['target_symbol']) in ('U', 'M', 'E')
    pconst = bool(re.search(r'@@[A-Z]B', s['target_symbol']))
    cand = [d for d in decls if d[3] == pconst and d[5] == want_virt]
    if not cand: return None, 'SIG_CV_OR_VIRTUAL'
    if len({(d[1], tuple(d[2])) for d in cand}) > 1:
        cand = [d for d in cand if len(d[2]) == len(rps)]
        if len({(d[1], tuple(d[2])) for d in cand}) > 1:
            # HP10 item 4: overload choice by parameter type. The PDB target symbol's parameter list (llvm-undname) names the overload;
            # keep the declarations whose normalized parameter types equal it (CSurface::Unswizzle(CSurfaceLockedRect &) 0x009F2E50
            # beside Unswizzle(unsigned long) 0x009F4360).
            tp = pdb_param_types(s['target_symbol'])
            if tp is not None: cand = [d for d in cand if tuple(ptype_key(x) for x in d[2]) == tp]
        if len({(d[1], tuple(d[2])) for d in cand}) != 1: return None, 'AMBIGUOUS_DECL'
    d = cand[0]
    # arity: the header's (PDB) parameters; a row parameter the body uses must exist in the header list
    for k in range(len(d[2]), len(rps)):
        if re.search(r'\b' + re.escape(names[k]) + r'\b', bodyc): return None, 'SIG_ARITY_USED_PARAM'
    names = (names + [f'arg{k}' for k in range(len(names), len(d[2]))])[:len(d[2])]
    shims = []
    for k, (p, hpt) in enumerate(zip(rps, d[2])):
        rp = norm_params(p)[0] if norm_params(p) else ''
        if (rp.endswith('*') and hpt.endswith('&')) or (rp.endswith('&') and hpt.endswith('*')):
            if not re.search(r'\b' + re.escape(names[k]) + r'\b', bodyc): continue
            # pointer in the row, reference in the PDB: the same pointee type binds a local pointer to the reference
            if rp.endswith('*') and hpt.endswith('&') and rp[:-1].strip() == hpt[:-1].strip():
                shims.append((k, rp)); continue
            return None, 'SIG_PTR_REF'
    # layouts: K from the HEAD row, the real class from a probe TU in the declaration's branch
    need = []
    for kind, ms in d[4]:
        if kind == 'guard': continue
        if kind == 'def': need.append(ms[0])
        elif kind != 'ndef': return None, 'COMPLEX_CONDITION'
    need += PREREQ.get(a, [])
    LK, errk = layouts('/home/user/FableDecomp/rebuild/src/compiled/' + e['Source'], INC_HEAD)
    has_data = any('(' not in x for x in [y.strip() for y in re.sub(r'\b(public|private|protected)\s*:', '', kbody).split(';')] if x)
    if K not in LK and (has_data or kvirt or (km.group(1) or '').strip()): return None, 'K_LAYOUT'
    pr = f'{W7}/work/lay/{a}_probe.cpp'
    pre = []
    for _ in range(8):
        # (a) a header's own `#error ... define FABLE_X ... before including it` adds FABLE_X (its stated prerequisite);
        # (b) `unknown type name 'X'` adds the shared header that defines X (engine/X.h, else fable_string.h, else the one definer)
        #     as a prerequisite include before the class header, as landed rows do (fable_string.h before CScriptThing.h).
        open(pr, 'w').write(''.join(f'#define {m}\n' for m in need) + ''.join(f'#include "{h}"\n' for h in pre) +
                            f'#include "{inc}"\nint fable_layout_probe_{a} = sizeof({real});\n')
        LR, errr = layouts(pr, INC_NEW)
        more = [x for l in errr if 'before including' in l for x in re.findall(r'\b(FABLE_[A-Z0-9_]+)\b', l.split('error:', 1)[1]) if x not in need]
        mpre = []
        for l in errr:
            mu = re.search(r"unknown type name '(\w+)'|use of undeclared identifier '(\w+)'|no template named '(\w+)'", l)
            if mu:
                h = type_home(next(g for g in mu.groups() if g))
                if h and h not in pre and h != inc and h not in mpre: mpre.append(h)
        if not errr or not (more or mpre): break
        need += [x for x in dict.fromkeys(more)]; pre += mpre[:1]
    if errr or real not in LR: return None, 'HEADER_ALONE_FAILS'
    RF = flat(real, LR); KF = kfields(K, LK) if K in LK else {}
    if kvirt and not any(x[2] == 'vptr' and x[1] == 0 for x in LR[real][2]): return None, 'STANDIN_VIRTUAL_REAL_NOT'
    # field uses in the body: this->f, (*this).f, bare f (not after . -> ::)
    used = [f for f in KF if re.search(r'(?<![\w.>:])' + re.escape(f) + r'\b', re.sub(r'this\s*->', '', bodyc))]
    repl = {}
    for f in used:
        off, sz, kind, typ = KF[f]
        if kind == 'bitfield': return None, 'FIELD_BITFIELD'
        tgt = map_field(off, sz, kind, RF)
        if not tgt:   # HP10 item 3: the K field's kind / size / type and the real class's members covering that offset
            cov = sorted({f'{x[0]}:{x[1]:x}+{(x[2] or 0):x}:{x[3]}' for x in RF if x[1] <= off < x[1] + max(x[2] or 0, 1)})[:4]
            return None, f'FIELD_NO_EXACT_MAP({f}@0x{off:x}) kind={kind} size={(sz or 0):x} type={typ} real=' + ('|'.join(cov) or 'NONE')
        repl[f] = tgt
    nb = body
    for f, t in repl.items():
        nb = re.sub(r'(this\s*->\s*)' + re.escape(f) + r'\b', lambda m: m.group(1) + t, nb)
        nb = re.sub(r'(?<![\w.>:])' + re.escape(f) + r'\b', t, nb)
    nb = re.sub(r'\b' + re.escape(K) + r'\b', real, nb)
    for k, rp in shims:
        nb = nb.replace('{', '{\n    ' + rp + ' ' + names[k] + ' = &' + names[k] + '_ref;', 1); names[k] = names[k] + '_ref'
    sig = ', '.join(f'{hpt} {names[k]}' for k, hpt in enumerate(d[2]))
    ret = re.sub(r'^(?:(?:public|private|protected)\s*:\s*)+', '', d[1]) if not mem.startswith('~') and mem != real else ''
    if mem == real:   # a constructor target: a stand-in body's trailing `return this;` is the constructor's implicit result
        nb = re.sub(r'\n?[ \t]*return\s+this\s*;(\s*\})$', r'\1', nb)
    newdef = (f'{ret} ' if ret else '') + f'{real}::{mem}({sig})' + (' const' if pconst else '') + '\n' + nb
    # assemble: K's declaration (whole lines, plus a #pragma pack pair that encloses only it) -> the include
    ls = src.rfind('\n', 0, km.start()) + 1; le = src.find('\n', kstop); le = len(src) if le < 0 else le
    if src[kstop:le].strip() and not src[kstop:le].strip().startswith('//'): return None, 'STANDIN_LINE_SHARED'
    dls = src.rfind('\n', 0, dm.start()) + 1
    if dls < le: return None, 'DEF_ON_STANDIN_LINE'
    pre_t, post_t = src[:ls], src[le + 1:dls]
    mp = re.search(r'#pragma\s+pack\s*\(\s*push\s*,\s*1\s*\)[^\n]*\n\s*$', pre_t)
    mq = re.match(r'\s*#pragma\s+pack\s*\(\s*pop\s*\)[^\n]*\n', post_t)
    if mp and mq: pre_t = pre_t[:mp.start()]; post_t = post_t[mq.end():]
    elif re.search(r'#pragma\s+pack', src): return None, 'PRAGMA_PACK'
    new = pre_t + ''.join(f'#include "{h}"\n' for h in pre if not re.search(r'#\s*include\s*"' + re.escape(h) + '"', src)) + f'#include "{inc}"\n' + post_t + newdef + src[bend:]
    dropped = []
    for nm in sorted(LR):
        if nm == real or '<' in nm or '::' in nm: continue
        for mloc in list(re.finditer(r'^[ \t]*(?:struct|class)\s+' + re.escape(nm) + r'\s*(?::[^;{]*)?\{', strip_comments(new), re.M)):
            nc = strip_comments(new); e2 = body_of(nc, mloc.start()); s2 = re.match(r'\s*;[ \t]*(//[^\n]*)?', nc[e2:])
            if not s2: continue
            l0 = new.rfind('\n', 0, mloc.start()) + 1
            new = new[:l0] + new[e2 + s2.end():].lstrip('\n') if nc[l0:mloc.start()].strip() == '' else new
            dropped.append(nm); break
    lines = new.split('\n')
    lf = [k for k, l in enumerate(lines) if re.match(r'^//\s*Leaf:', l)]
    note = [f"// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `{K}` replaced by the shared header",
            f"//   {inc} (declaration line {d[0] + 1}{', virtual' if d[5] else ''}{', opt-in ' + ' + '.join(need) if need else ''}); defined on the real class in",
            f"//   the Ego_r.pdb / FableWin.pdb spelling. Was {s['self_spelling']}. Fields by offset: " + (', '.join(f'{f} -> {t}' for f, t in repl.items()) or 'none') + '.'] + \
           ([f"//   Local models the header defines, dropped: {', '.join(dropped)}."] if dropped else []) + \
           ([f"//   Prerequisite includes (unknown types of the header alone): {', '.join(pre)}."] if pre else [])
    if lf: lines[lf[0]] = '// Leaf: ' + s['target_symbol']
    top = ([] if lf else ['// Leaf: ' + s['target_symbol']]) + note + [f'#define {m}' for m in need if not re.search(r'#\s*define\s+' + m + r'\b', src)]
    fi = next((k for k, l in enumerate(lines) if re.match(r'\s*#\s*include\b', l)), 0)
    lines[fi:fi] = top
    txt = '\n'.join(lines)
    # row-level prerequisite includes: an incomplete or unknown type in the generated row adds the header that defines it
    for _ in range(4):
        tp = f'{W7}/work/lay/{a}_row.cpp'; open(tp, 'w', encoding='utf-8').write(txt)
        r = subprocess.run(CL[:-2] + ['-I' + INC_NEW, '-idirafter', '/home/user/FableDecomp/rebuild/include', tp], capture_output=True, text=True, errors='replace')
        add = None
        for l in r.stderr.split('\n'):
            mu = re.search(r"incomplete type '(?:const )?(\w+)'|unknown type name '(\w+)'", l)
            if mu:
                h = type_home(next(g for g in mu.groups() if g))
                if h and h != inc and not re.search(r'#\s*include\s*"' + re.escape(h) + '"', txt): add = h; break
        if not add: break
        txt = txt.replace(f'#include "{inc}"\n', f'#include "{add}"\n#include "{inc}"\n', 1)
        txt = txt.replace('//   Prerequisite includes (unknown types of the header alone): ', f'//   Prerequisite includes (unknown types): {add}, ', 1) if 'Prerequisite includes' in txt else \
              re.sub(r'(\n#define |\n#include )', f'\n//   Prerequisite includes (unknown types): {add}.' + r'\1', txt, count=1)
    # the PDB spelling check: clang (i686-pc-windows-msvc mangling) must define the target symbol (else the header declaration is
    # not the PDB signature: a header-lane fix, DEF_NOT_PDB); a row that clang cannot compile is a precheck hold (ROW_CLANG_FAIL)
    tp = f'{W7}/work/lay/{a}_row.cpp'; open(tp, 'w', encoding='utf-8').write(txt); ob = f'{W7}/work/lay/{a}_row.o'
    r = subprocess.run([x for x in CL[:-2] if x != '-fsyntax-only'] + ['-I' + INC_NEW, '-idirafter', '/home/user/FableDecomp/rebuild/include', '-c', '-o', ob, tp],
                       capture_output=True, text=True, errors='replace')
    if r.returncode != 0:
        el = next((l for l in r.stderr.split('\n') if ' error: ' in l), '?')
        return None, 'ROW_CLANG_FAIL:' + re.sub(r'^.*? error: ', '', el)[:80].replace('\t', ' ')
    nmo = subprocess.run(['nm', ob], capture_output=True, text=True, errors='replace').stdout
    defd = {l.split()[-1] for l in nmo.split('\n') if len(l.split()) == 3 and l.split()[1] not in 'Uw'}
    if s['target_symbol'] not in defd:
        near = [x for x in defd if f'?{mem}@{real}@@' in x or x.startswith(f'??0{real}@@') or x.startswith(f'??1{real}@@')]
        return None, 'DEF_NOT_PDB:' + (near[0] if near else 'none')
    return txt, 'OK'

for a in addrs:
    s = scr.get(a); e = ent.get(a)
    if not s: verdict(a, 'HOLD', 'NOT_IN_SCREEN'); continue
    if not e: verdict(a, 'HOLD', 'NOT_LANDED'); continue
    if a in T3: verdict(a, 'HOLD', 'T3_LINE'); continue
    if lock_owner(a) not in ('released', 'HP14'): verdict(a, 'HOLD', 'LOCK_HELD:' + lock_owner(a)); continue
    real, mem, nsp = parse_pdb(s['target_symbol']); K, kmem = parse_self(s['self_spelling'])
    if not real or not K: verdict(a, 'HOLD', 'SPECIAL_SYMBOL'); continue
    if nsp: verdict(a, 'HOLD', 'NAMESPACED_CLASS', real); continue
    if not all(s['target_symbol'] in P for P in PDBN): verdict(a, 'HOLD', 'ID_NOT_BOTH_PDB', real); continue
    hs = find_header(real)
    if not hs: verdict(a, 'HOLD', 'NO_HEADER', real); continue
    hp = hs[0]; inc = os.path.relpath(hp, os.environ.get('HP7_HDR_ROOT', 'rebuild/include'))
    decls = header_decls(hp, real, mem)
    if not decls: verdict(a, 'HOLD', 'NOT_DECLARED', real, inc); continue
    src = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8').read()
    if re.search(r'#\s*include\s*"' + re.escape(inc) + '"', src): verdict(a, 'HOLD', 'HEADER_ALREADY_INCLUDED', real, inc); continue
    if K == real: verdict(a, 'HOLD', 'K_IS_REAL', real, inc); continue
    try:
        txt, why = port_row(a, s, e, real, mem, K, kmem, hp, inc, decls)
    except Exception as ex:
        txt, why = None, 'GEN_ERROR:' + type(ex).__name__
    if txt is None: verdict(a, 'HOLD', why, real, inc); continue
    open(f'{out}/{a}.cpp', 'w', encoding='utf-8').write(txt); verdict(a, 'OK', '-', real, inc)
with open(vout, 'w') as o:
    o.write('address\tverdict\treason\tclass\theader\tmacros\n'); [o.write('\t'.join(x) + '\n') for x in vrows]
