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
    out = {}; cur = None; err = [l for l in r.stderr.split('\n') if ' error: ' in l]
    for l in r.stdout.split('\n') + r.stderr.split('\n'):
        if l.startswith('*** Dumping AST Record Layout'): cur = None; continue
        m = re.match(r'^\s*(\d+)(?::\d+-\d+)? \| (\s*)(.*)$', l)
        if m:
            off, ind, rest = int(m.group(1)), len(m.group(2)), m.group(3)
            if cur is None:
                nm = re.sub(r'^(class|struct|union)\s+', '', rest).strip(); cur = [nm, 0, []]; out[nm] = cur; continue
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

def port_row(a, s, e, real, mem, K, kmem, hp, inc, decls):
    """The ported text, or (None, reason)."""
    src = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8').read(); sc = strip_comments(src)
    km = list(re.finditer(r'^[ \t]*(?:struct|class)\s+' + re.escape(K) + r'\b\s*(?::\s*([^{;]*))?\{', sc, re.M))
    if len(km) != 1: return None, 'STANDIN_NOT_FOUND' if not km else 'STANDIN_TWICE'
    km = km[0]
    kend = body_of(sc, km.start()); semi = re.match(r'\s*;', sc[kend:])
    if not semi: return None, 'STANDIN_SHAPE'
    kstop = kend + semi.end(); kbody = sc[km.end():kend - 1]
    if km.group(1) and km.group(1).strip(): return None, 'STANDIN_HAS_BASE'
    # member functions K declares other than kmem: hold if any is used or defined
    others = [m.group(1) for m in re.finditer(r'(\w+)\s*\([^;{]*\)\s*(?:const)?\s*(?:=\s*0)?\s*[;{]', kbody) if m.group(1) != kmem]
    if 'virtual' in kbody: return None, 'STANDIN_VIRTUAL'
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
    cand = [d for d in decls if len(d[2]) == len(rps) and d[3] == pconst and d[5] == want_virt]
    if not cand: return None, 'SIG_ARITY_OR_CV'
    sigs = {(d[1], tuple(d[2])) for d in cand}
    if len(sigs) > 1: return None, 'AMBIGUOUS_DECL'
    d = cand[0]
    for k, (p, hpt) in enumerate(zip(rps, d[2])):
        rp = norm_params(p)[0] if norm_params(p) else ''
        if (rp.endswith('*') and hpt.endswith('&')) or (rp.endswith('&') and hpt.endswith('*')):
            if re.search(r'\b' + re.escape(names[k]) + r'\b', bodyc): return None, 'SIG_PTR_REF'
    # layouts: K from the HEAD row, the real class from a probe TU in the declaration's branch
    need = []
    for kind, ms in d[4]:
        if kind == 'guard': continue
        if kind == 'def': need.append(ms[0])
        elif kind != 'ndef': return None, 'COMPLEX_CONDITION'
    need += PREREQ.get(a, [])
    LK, errk = layouts('/home/user/FableDecomp/rebuild/src/compiled/' + e['Source'], INC_HEAD)
    if K not in LK: return None, 'K_LAYOUT'
    pr = f'{W7}/work/lay/{a}_probe.cpp'
    open(pr, 'w').write(''.join(f'#define {m}\n' for m in need) + f'#include "{inc}"\nint fable_layout_probe_{a} = sizeof({real});\n')
    LR, errr = layouts(pr, INC_NEW)
    if errr or real not in LR: return None, 'HEADER_ALONE_FAILS'
    RF = flat(real, LR); KF = kfields(K, LK)
    # field uses in the body: this->f, (*this).f, bare f (not after . -> ::)
    used = [f for f in KF if re.search(r'(?<![\w.>:])' + re.escape(f) + r'\b', re.sub(r'this\s*->', '', bodyc))]
    repl = {}
    for f in used:
        off, sz, kind, typ = KF[f]
        if kind == 'bitfield': return None, 'FIELD_BITFIELD'
        tgt = map_field(off, sz, kind, RF)
        if not tgt: return None, f'FIELD_NO_EXACT_MAP({f}@0x{off:x})'
        repl[f] = tgt
    nb = body
    for f, t in repl.items():
        nb = re.sub(r'(this\s*->\s*)' + re.escape(f) + r'\b', lambda m: m.group(1) + t, nb)
        nb = re.sub(r'(?<![\w.>:])' + re.escape(f) + r'\b', t, nb)
    nb = re.sub(r'\b' + re.escape(K) + r'\b', real, nb)
    sig = ', '.join(f'{hpt} {names[k]}' for k, hpt in enumerate(d[2]))
    ret = d[1] if not mem.startswith('~') and mem != real else ''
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
    new = pre_t + f'#include "{inc}"\n' + post_t + newdef + src[bend:]
    lines = new.split('\n')
    lf = [k for k, l in enumerate(lines) if re.match(r'^//\s*Leaf:', l)]
    note = [f"// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `{K}` replaced by the shared header",
            f"//   {inc} (declaration line {d[0] + 1}{', virtual' if d[5] else ''}{', opt-in ' + ' + '.join(need) if need else ''}); defined on the real class in",
            f"//   the Ego_r.pdb / FableWin.pdb spelling. Was {s['self_spelling']}. Fields by offset: " + (', '.join(f'{f} -> {t}' for f, t in repl.items()) or 'none') + '.']
    if lf: lines[lf[0]] = '// Leaf: ' + s['target_symbol']
    top = ([] if lf else ['// Leaf: ' + s['target_symbol']]) + note + [f'#define {m}' for m in need if not re.search(r'#\s*define\s+' + m + r'\b', src)]
    fi = next((k for k, l in enumerate(lines) if re.match(r'\s*#\s*include\b', l)), 0)
    lines[fi:fi] = top
    return '\n'.join(lines), 'OK'

for a in addrs:
    s = scr.get(a); e = ent.get(a)
    if not s: verdict(a, 'HOLD', 'NOT_IN_SCREEN'); continue
    if not e: verdict(a, 'HOLD', 'NOT_LANDED'); continue
    if a in T3: verdict(a, 'HOLD', 'T3_LINE'); continue
    if lock_owner(a) not in ('released', 'HP13'): verdict(a, 'HOLD', 'LOCK_HELD:' + lock_owner(a)); continue
    real, mem, nsp = parse_pdb(s['target_symbol']); K, kmem = parse_self(s['self_spelling'])
    if not real or not K: verdict(a, 'HOLD', 'SPECIAL_SYMBOL'); continue
    if nsp: verdict(a, 'HOLD', 'NAMESPACED_CLASS', real); continue
    if not all(s['target_symbol'] in P for P in PDBN): verdict(a, 'HOLD', 'ID_NOT_BOTH_PDB', real); continue
    hs = find_header(real)
    if not hs: verdict(a, 'HOLD', 'NO_HEADER', real); continue
    hp = hs[0]; inc = hp.replace('rebuild/include/', '')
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
