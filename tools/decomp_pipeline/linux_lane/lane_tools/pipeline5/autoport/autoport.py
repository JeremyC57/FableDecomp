#!/usr/bin/env python3
"""autoport.py: automatic header port of one landed row (naming lane, PLAN5).

  autoport.py ADDR NEW_SYMBOL [--out DIR] [--keep] [--max-preludes N]

Run with the compiler env (FABLE_VC71_ENV) and FABLE_ROOT = a scratch worktree (never the shared checkout). The worktree row source (and, when a
declaration is missing, the shared header) is rewritten in place; with a failure the tree is restored. One JSON line is printed:
  {"addr","sym","status":"PORTED"|"LEFT","reason",...,"secs"}
Steps: 1 find the row + its stand-in; 2 include engine/<Class>.h under a prelude mined from landed includers, add a guarded add-only
opt-in for a missing declaration; 3 rewrite the body onto real members (offsets measured by compiling probes, not read from the PDB
table: retail layouts sit below Ego_r); 4 compile (VC7.1 as verify_and_land grades) and compare the leaf COMDAT with HEAD's
(kit/leafeq.py, the gate's 7d); 5 variants (prelude x pragma placement). The tool never reads a landed answer."""
import os, re, sys, subprocess, json, time, struct
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); import p5cfg   # noqa: E402  settings (README.md)
p5cfg.export_env()                   # FABLE_ROOT for verify_and_land, run standalone too
W = p5cfg.ROOT; WORK = p5cfg.WORK
LT = f'{W}/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, f'{W}/tools/decomp_pipeline'); sys.path.insert(0, LT + '/naming_batch'); sys.path.insert(0, LT + '/coordinator')
import verify_and_land as V          # noqa: E402
import census_pairs as CP            # noqa: E402
from objeq_rename import coff, N     # noqa: E402
T = int(os.environ.get('C32X_CC_TIMEOUT', '150'))
HEADREV = subprocess.run(['git', '-C', W, 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip()
def _run_tool(exe, args, e, _t=T):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors='replace', env=e, timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd, 124, '', f'TIMEOUT after {_t} s')
V.run_tool = _run_tool
NCC = [0]
def cc(src, obj, flags):
    NCC[0] += 1
    if os.path.exists(obj): os.unlink(obj)
    fl = V.BASE_FLAGS + flags
    r = V.cl(['/nologo', '/c'] + fl + V.row_defines(fl) + [f'/Fo{obj}', src], V.env())
    out = (r.stdout or '') + (r.stderr or '')
    return (r.returncode == 0 and os.path.exists(obj)), out
def cpp(src, flags):
    fl = V.BASE_FLAGS + flags
    r = V.cl(['/nologo', '/E'] + fl + V.row_defines(fl) + [src], V.env())
    return r.stdout or ''
ERR = re.compile(r'\((\d+)\)\s*:\s*(?:fatal )?error (C\d+)\s*:\s*(.*)')
def errors(out, base=None):
    r = []
    for l in out.splitlines():
        m = ERR.search(l)
        if m and (base is None or base.lower() in l.lower()): r.append((int(m.group(1)), m.group(2), m.group(3)))
    return r
def allerrors(out): return [(m.group(2), m.group(3)) for m in map(ERR.search, out.splitlines()) if m]

# ---------- text helpers
def mask(t):
    """comments and string / char literals blanked, same length"""
    o = list(t); i = 0; n = len(t)
    while i < n:
        c = t[i]
        if t.startswith('//', i):
            j = t.find('\n', i); j = n if j < 0 else j
            for k in range(i, j): o[k] = ' '
            i = j
        elif t.startswith('/*', i):
            j = t.find('*/', i); j = n if j < 0 else j + 2
            for k in range(i, j):
                if o[k] != '\n': o[k] = ' '
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and t[j] != c and t[j] != '\n':
                j += 2 if t[j] == '\\' else 1
            for k in range(i + 1, min(j, n)): o[k] = ' '
            i = j + 1
        else: i += 1
    return ''.join(o)
def match(m, i, a='{', b='}'):
    d = 0
    for k in range(i, len(m)):
        if m[k] == a: d += 1
        elif m[k] == b:
            d -= 1
            if d == 0: return k
    return -1
def split_top(s):
    out = []; d = 0; cur = ''
    for c in s:
        if c in '<(': d += 1
        elif c in '>)': d -= 1
        if c == ',' and d == 0: out.append(cur.strip()); cur = ''
        else: cur += c
    if cur.strip(): out.append(cur.strip())
    return out
def find_class(t, m, name):
    """span (start, end past `;`) of the definition `class|struct|union|enum name ... { ... };` in t (m = mask(t))"""
    for x in re.finditer(r'(?m)^[ \t]*(?:template\s*<[^;{]*>\s*)?(?:typedef\s+)?(?:class|struct|union|enum)\s+%s\b[^;{()]*\{' % re.escape(name), m):
        e = match(m, x.end() - 1)
        if e < 0: continue
        k = m.find(';', e)
        if k < 0 or m[e + 1:k].strip(' \t\n\\') and not re.fullmatch(r'[\s\w*,]*', m[e + 1:k]): continue
        return x.start(), k + 1
    return None

# ---------- names
def undname(sym):
    r = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.strip().splitlines()
    return r[-1] if len(r) > 1 and 'error' not in r[-1] else None
UND = re.compile(r'^(?:(public|protected|private): )?(static |virtual )?(?:(.*?) )?(__thiscall|__cdecl|__stdcall|__fastcall) (.+)\((.*)\)\s*(const)?$')
def parse_sym(sym):
    u = undname(sym) if sym.startswith('?') else None
    if not u: return None
    m = UND.match(u)
    if not m: return None
    acc, sv, ret, ccv, qn, par, cst = m.groups()
    d = 0; cut = -1                                   # last top-level ::
    for i, c in enumerate(qn):
        if c == '<': d += 1
        elif c == '>': d -= 1
        elif c == ':' and d == 0 and qn[i:i + 2] == '::': cut = i
    cls, name = (qn[:cut], qn[cut + 2:]) if cut >= 0 else ('', qn)
    fx = lambda s: s.replace('>>', '> >').replace('>>', '> >')
    ps = [] if par.strip() in ('void', '') else [fx(p) for p in split_top(par)]
    return dict(acc=acc, static=(sv or '').strip() == 'static', virtual=(sv or '').strip() == 'virtual', ret=fx(ret or ''), cc=ccv,
                cls=cls, name=name, params=ps, const=bool(cst), und=u)

# ---------- the row
class Left(Exception):
    def __init__(s, reason, detail=''): s.reason = reason; s.detail = detail
SELF = {}
def self_of(a):
    if not SELF:
        for l in open(f'{W}/rebuild/oracles/self_symbols.tsv', errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 1: SELF[q[0].lower()] = q[1]
    return SELF.get(a)
def find_def(t, m, cls, name):
    """the definition of [cls::]name in t: dict(start, sig_end, body=(lbrace, rbrace), params, const, qualified)"""
    nb = r'\b' if (name[:1].isalnum() or name[:1] == '_') else r'(?<![\w~])'        # TOOL-5a: a destructor name starts with ~ (no word boundary before it)
    nm = re.escape(name) if not name.startswith('~') else r'~\s*' + re.escape(name[1:])
    pat = r'(?:\b%s\s*::\s*)?%s%s\s*\(' % (re.escape(cls), nb, nm) if cls else r'%s%s\s*\(' % (nb, nm)
    best = None
    for x in re.finditer(pat, m):
        p1 = match(m, x.end() - 1, '(', ')')
        if p1 < 0: continue
        y = re.match(r'\s*(const)?\s*(:(?!:)[^{};]*?)?\{', m[p1 + 1:])       # TOOL-5a: a constructor's initializer list sits before the body
        if not y: continue
        lb = p1 + y.end(); rb = match(m, lb)
        init = t[p1 + 1 + y.start(2):p1 + 1 + y.end(2)].strip() if y.group(2) else ''
        st = m.rfind('\n', 0, x.start()) + 1
        if m[st:x.start()].strip() == '' and st > 0:           # return type on the line above
            st2 = m.rfind('\n', 0, st - 1) + 1
            if m[st2:st].strip() and not m[st2:st].rstrip().endswith((';', '}', '{')): st = st2
        if re.search(r'[;{}=]', m[st:x.start()]): continue      # a call, not a definition
        d = dict(start=st, body=(lb, rb), params=split_top(t[x.end():p1]), const=bool(y.group(1)), qualified='::' in m[x.start():x.end()],
                 head=t[st:x.start()], init=init)
        if best is None or d['qualified']: best = d
    return best
KW = set('if else for while do return switch case break continue sizeof new delete this const static long int short char unsigned signed float double bool void struct class union enum true false goto default typedef volatile register inline __forceinline reinterpret_cast static_cast const_cast dynamic_cast operator template typename public private protected virtual __fastcall __thiscall __cdecl __stdcall'.split())

def probe_values(obj, pref):
    secs, syms = coff(obj); r = {}
    for s in syms.values():
        if s['sec'] > 0 and pref in s['name']:
            raw = secs[s['sec'] - 1]['raw']; r[s['name']] = raw[s['value']:]
    return r
def probe_offsets(text, expr_of, names, src, obj, flags, wrap=None):
    """offsets of the candidate member names: one probe line each, erroring lines dropped until the TU compiles. -> {name: offset}"""
    names = list(names)
    for _ in range(12):
        if not names: return {}
        lines = ['    (int)&(%s),' % expr_of(n) for n in names]
        body = 'static const int __ap_t[] = {\n' + '\n'.join(lines) + '\n    -1 };\n'
        tu = text + '\n' + (wrap[0] + body + wrap[1] if wrap else 'extern const int* const __ap_p;\n' + body + 'extern const int* const __ap_p = __ap_t;\n')
        base = tu[:tu.rfind('static const int __ap_t')].count('\n') + 2      # 1-based line of the first probe line
        open(src, 'w').write(tu)
        ok, out = cc(src, obj, flags)
        if ok:
            for k, raw in probe_values(obj, '__ap_t').items():
                v = struct.unpack_from('<%di' % (len(names) + 1), raw, 0)
                if v[-1] == -1: return dict(zip(names, v[:-1]))
            raise Left('probe_table_not_constant')
        bad = {l - base for l, c, msg in errors(out, os.path.basename(src)) if 0 <= l - base < len(names)}
        if not bad:
            raise Left('probe_compile', '; '.join('%s %s' % e for e in allerrors(out)[:3]))
        names = [n for i, n in enumerate(names) if i not in bad]
    return {}

TOPLINE = re.compile(r'^\s*(#\s*(define|include|undef|pragma|ifdef|ifndef|endif|if|else|elif)\b.*|(class|struct|enum)\s+\w+\s*;.*|//.*|)$')
def top_block(t):
    """the leading block of a row: (comment/blank/preprocessor/forward-declaration lines, rest)"""
    L = t.split('\n'); i = 0
    while i < len(L) and TOPLINE.match(L[i]): i += 1
    return L[:i], L[i:]
def mine_preludes(cls_hdr, exclude, cap, simple=''):
    """prelude candidates (define / include / forward-declaration lines, no pragmas) of landed rows that include the header:
    rows that are members of the class first, then shorter first; macro-trick preludes (#undef, non-FABLE defines) are skipped"""
    r = subprocess.run(['git', '-C', W, 'grep', '-l', '#include "%s"' % cls_hdr, '--', 'rebuild/src/compiled'], capture_output=True, text=True).stdout.split()
    cnt = {}; self_of('0')
    for f in r:
        if f.endswith('_test.cpp') or f in exclude: continue
        top, _ = top_block(open(f'{W}/{f}', errors='replace').read())
        pl = tuple(re.sub(r'\s*//.*$', '', l).strip() for l in top if l.strip() and not l.strip().startswith('//') and 'pragma' not in l)
        if not any(cls_hdr in l for l in pl): continue
        if any(re.match(r'#\s*undef', l) or (re.match(r'#\s*define', l) and not re.match(r'#\s*define\s+(FABLE_|_)\w+\s*\d*$', l)) for l in pl): continue
        mm = re.search(r'_([0-9a-f]{8})\.cpp$', f); ss = SELF.get(mm.group(1), '') if mm else ''
        w = 2 if ('@%s@@' % simple) in ss and '_Retail' not in ss else 0
        cnt[pl] = max(cnt.get(pl, 0), w)
    return [list(p) for p, _ in sorted(cnt.items(), key=lambda kv: (-kv[1], len(kv[0])))][:cap]

def class_span_in_cpp(pp, cname):
    """in preprocessed text: (header path, line of the closing brace, class body text, bases) of the definition of class cname"""
    simple = cname.split('::')[-1].split('<')[0]
    hit = None
    for x in re.finditer(r'\b(?:class|struct)\s+%s\b([^;{()]*)\{' % re.escape(simple), pp):
        if re.search(r'\benum\b|\bfriend\b', pp[max(0, x.start() - 12):x.start()]): continue
        e = match(pp, x.end() - 1)
        if e < 0: continue
        hit = (x, e)                                  # the last definition wins (earlier ones are other templates' bodies / unlikely)
        break
    if not hit: return None
    x, e = hit
    f = None; ln = 0                                  # walk #line markers up to e
    pos = 0
    for l in pp[:e].split('\n'):
        mm = re.match(r'#line (\d+) "(.*)"', l)
        if mm: ln = int(mm.group(1)) - 1; f = mm.group(2)
        else: ln += 1
    bases = re.findall(r'(?:public|protected|private|virtual|\s|,|:)+([\w:]+)', x.group(1)) if ':' in x.group(1) else []
    return f, ln, pp[x.end():e], bases
def member_names(pp, cname, seen=None, depth=0):
    seen = seen if seen is not None else set()
    sp = class_span_in_cpp(pp, cname)
    if not sp or cname in seen or depth > 6: return []
    seen.add(cname)
    ids = [i for i in re.findall(r'\b([A-Za-z_]\w*)\s*(?=[;\[,:=])', re.sub(r'\([^()]*\)', '()', sp[2])) if i not in KW]
    out = list(dict.fromkeys(ids))
    for b in sp[3]: out += member_names(pp, b, seen, depth + 1)
    return list(dict.fromkeys(out))

def typed_base_call(prel, flags, d, base, obj_base):
    """Full-type override proof (coordinator, 2026-12-18): VC7.1 itself resolves the base declaration. A probe class derived from the
    row's class calls `this->Base::Name(args)` non-virtually with arguments of exactly the PDB parameter types (inline expansion off);
    the call's relocation target is the decorated name of the base declaration. It must equal the row's symbol in return type, calling
    convention, every parameter type and constness (compared through the demangler, never by editing the decorated string). Returns the
    base's decorated name; raises Left('virtual_signature_mismatch' / 'virtual_signature_unproven')."""
    def arg(t):
        t = t.strip()
        if t.endswith('&'): t = t[:-1].strip()
        return '*(%s *)0' % t
    dtor = d['name'].startswith('~')
    if dtor: raise Left('virtual_signature_unproven', 'destructors are proven by the ??_G recipe, not here')
    call = 'this->%s::%s(%s);' % (base, d['name'], ', '.join(arg(t) for t in d['params']))
    tu = '\n'.join(prel) + '\nstruct __ap_D : public %s { void __ap_f()%s; };\n#pragma inline_depth(0)\nvoid __ap_D::__ap_f()%s { %s }\n' % (
        d['cls'], ' const' if d['const'] else '', ' const' if d['const'] else '', call)
    src = obj_base + '_ovr.cpp'; obj = obj_base + '_ovr.obj'; open(src, 'w').write(tu)
    ok, out = cc(src, obj, flags)
    if not ok: raise Left('virtual_signature_mismatch', 'no base declaration takes the PDB parameter types: ' + '; '.join('%s %s' % e for e in allerrors(out)[:2])[:240])
    secs, syms = coff(obj); f = [s for s in syms.values() if '__ap_f@__ap_D' in s['name'] and s['sec'] > 0]
    if len(f) != 1: raise Left('virtual_signature_unproven', 'probe function not found')
    tg = [syms[i]['name'] for o, i, t in secs[f[0]['sec'] - 1]['rel']]
    cand = [(x, parse_sym(x)) for x in dict.fromkeys(tg) if x.startswith('?')]
    cand = [(x, q) for x, q in cand if q and q['name'] == d['name'] and q['cls'] != d['cls']]
    if len(cand) != 1: raise Left('virtual_signature_unproven', 'the probe call binds %d base functions named %s (%s)' % (len(cand), d['name'], ' '.join(tg)[:160]))
    x, q = cand[0]
    for k in ('ret', 'cc', 'params', 'const'):
        if q[k] != d[k]: raise Left('virtual_signature_mismatch', 'base declaration is %s (%s differs)' % (x, k))
    if not q['virtual']: raise Left('virtual_not_an_override', 'base declaration %s is not virtual' % x)
    return x

def prove_override(pp, d, addr, prel=None, flags=None, obj_base=None):
    """Safety rule (owner, 2026-12-18): a virtual declaration may be added only when it overrides a base-class virtual of the same
    signature (proved from the preprocessed header chain) AND the row's retail vftable slot is a slot the declaring base already has
    (Fable.exe RTTI, vt_slot.py), with the same method name there when that slot's function is named. Raises Left otherwise."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vt_slot
    sp = class_span_in_cpp(pp, d['cls'])
    if not sp: raise Left('virtual_override_unproven', 'class not found')
    want = (len(d['params']), d['const']); found = None; todo = list(sp[3]); seen = set()
    while todo and not found:
        b = todo.pop(0)
        if b in seen: continue
        seen.add(b); bs = class_span_in_cpp(pp, b)
        if not bs: continue
        for x in re.finditer(r'\bvirtual\b[^;{}]*?\b%s\s*\(' % re.escape(d['name']), bs[2]):
            e = match(bs[2], x.end() - 1, '(', ')'); ps = split_top(bs[2][x.end():e]); ps = [] if ps == ['void'] else ps
            tail = re.match(r'\s*(const)?', bs[2][e + 1:e + 12])
            if (len(ps), bool(tail and tail.group(1))) == want: found = b.split('::')[-1]; break
        todo += bs[3]
    if not found: raise Left('virtual_not_an_override', 'no base of %s declares virtual %s with %d parameters%s' % (d['cls'], d['name'], want[0], ' const' if want[1] else ''))
    if prel is None: raise Left('virtual_signature_unproven', 'no prelude to compile the typed base call under')
    based = typed_base_call(prel, flags or [], d, found, obj_base)
    mine = [(tn, va, i) for tn, va, i in vt_slot.slots_of(int(addr, 16)) if tn in ('.?AV%s@@' % d['cls'].split('::')[-1], '.?AU%s@@' % d['cls'].split('::')[-1])]
    if not mine: raise Left('virtual_slot_unproven', 'row address is in no retail vftable of %s' % d['cls'])
    bv = vt_slot.vftables_of(found)
    if not bv: raise Left('virtual_slot_unproven', 'base %s has no retail RTTI vftable' % found)
    i = mine[0][2]; ba = vt_slot.slot_addr(bv[0], i)
    if ba is None: raise Left('virtual_slot_mismatch', 'row slot %d is past the vftable of base %s' % (i, found))
    bn = self_of('%08x' % ba) or ''
    q = parse_sym(bn) if bn.startswith('?') else None
    if q and q['cls'] and q['name'] != d['name'] and 'purecall' not in bn: raise Left('virtual_slot_mismatch', 'base %s slot %d is %s' % (found, i, q['name']))
    return dict(base=found, slot=i, base_decl=based)

def pdb_sets(sym):
    """the PDB name sets (ghidra_out) that hold the decorated name"""
    out = []
    for k, f in (('Ego_r', 'egor_pdb_names.tsv'), ('FableWin', 'fablewin_pdb_names.tsv'), ('Ego_d', 'egod_carved_names.tsv')):
        p = f'{W}/ghidra_out/{f}'
        if os.path.exists(p) and subprocess.run(['grep', '-qF', '--', sym, p]).returncode == 0: out.append(k)
    return out
def prove_new_virtual(prel, flags, d, addr, sym, optin, obj_base):
    """Owner rule 2026-12-18 (EXTRA_RULES, proven new virtuals), conditions (a) and (b): the row's address sits at slot N of the class's
    primary retail vftable (RTTI COL offset 0), and with the opt-in on VC7.1 itself places the declaration at slot N: the member pointer
    `&Class::Name` binds the vcall thunk ??_9Class@@$B<offset>AE, whose offset must be 4 * N (so the declaration, appended after the
    header's virtuals, shifts no other slot). The name must be virtual in a PDB name set under this class. Raises Left (refused)."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vt_slot
    simple = d['cls'].split('::')[-1]
    mine = [(va, fs.index(int(addr, 16))) for tn, off, va, fs in vt_slot._tables() if tn in ('.?AV%s@@' % simple, '.?AU%s@@' % simple) and off == 0 and int(addr, 16) in fs]
    if len(mine) != 1: raise Left('virtual_slot_unproven', 'row address is in %d primary retail vftables of %s' % (len(mine), d['cls']))
    vft, n = mine[0]
    sets = pdb_sets(sym)
    if not sets: raise Left('virtual_slot_unproven', 'the name is in no PDB name set')
    ps = ', '.join(d['params']) or 'void'
    tu = '\n'.join(['#define %s' % optin] + prel) + '\nstruct __ap_V : public %s { static const void* __ap_g(); };\ntypedef %s (%s::*__ap_pm)(%s)%s;\n' % (
        d['cls'], d['ret'] or 'void', d['cls'], ps, ' const' if d['const'] else '') + 'static __ap_pm __ap_v;\nconst void* __ap_V::__ap_g() { __ap_v = &__ap_V::%s; return &__ap_v; }\n' % d['name']
    src = obj_base + '_vnew.cpp'; obj = obj_base + '_vnew.obj'; open(src, 'w').write(tu)
    ok, out = cc(src, obj, flags)
    if not ok: raise Left('virtual_slot_unproven', 'slot probe does not compile: ' + '; '.join('%s %s' % e for e in allerrors(out)[:2])[:200])
    th = [s['name'] for s in coff(obj)[1].values() if s['name'].startswith('??_9')]
    und = [undname(x) or '' for x in dict.fromkeys(th)]
    offs = [int(m.group(1)) for m in (re.search(r"`vcall'\{(\d+),", u) for u in und) if m]
    if len(offs) != 1: raise Left('virtual_slot_unproven', 'slot probe binds %d vcall thunks' % len(offs))
    if offs[0] != 4 * n: raise Left('virtual_slot_mismatch', 'the declaration lands at slot %d, retail has the row at slot %d of vftable 0x%08X' % (offs[0] // 4, n, vft))
    if os.environ.get('HPORT_NEW_VIRTUAL') != '1':   # rule (b) also wants the TPI introducing slot compared; no reader on the lane yet
        raise Left('virtual_tpi_check_not_automated', 'slot %d of vftable 0x%08X placed exactly; set HPORT_NEW_VIRTUAL=1 once the TPI introducing slot is checked' % (n, vft))
    return dict(row=addr, cls=d['cls'], slot=n, vftable='0x%08X' % vft, pdb_sets=sets, symbol=sym,
                evidence='retail RTTI vftable slot %d (COL offset 0) = row address; VC7.1 vcall thunk offset %d with the opt-in on; TPI introducing slot not read by the tool' % (n, offs[0]))

def decl_text(d, pnames):
    ps = ', '.join('%s %s' % (t, n) if n else t for t, n in zip(d['params'], pnames))
    pre = 'static ' if d['static'] else 'virtual ' if d['virtual'] else ''
    return '%s%s%s(%s)%s;' % (pre, d['ret'] + ' ' if d['ret'] else '', d['name'], ps, ' const' if d['const'] else '')

def port(addr, sym, outdir, maxpre=6, keep=False, siblings=(), optin_name=None):
    t0 = time.time(); info = dict(addr=addr, sym=sym)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import reserved
    rw = reserved.why(addr)
    if rw: raise Left('reserved', rw)
    d = parse_sym(sym)
    if not d: raise Left('target_not_demangled')
    if not d['cls']: raise Left('target_not_a_member')
    if '`' in d['und']: raise Left('target_compiler_generated', d['name'])
    if d['name'].startswith('operator') or '<' in d['name'] or sym.startswith('??$'): raise Left('target_operator_or_template')
    if '(__' in d['und'].split('(', 1)[1] or '(*' in d['und']: raise Left('target_function_pointer_type')
    cat = CP.catalog(W); kv = cat.get(addr)
    if not kv: raise Left('no_catalog_row')
    flags = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3', 'none')]
    rel = 'rebuild/src/compiled/' + kv['Source'].replace('\\', '/'); path = f'{W}/{rel}'
    info['file'] = rel
    head = open(path, errors='replace').read()
    if re.match(r'\s*(//[^\n]*\n\s*)*#include "\.\./src/compiled', head) and head.count('\n') < 40 and '{' not in mask(head): raise Left('row_is_alias_include')
    hsym = self_of(addr)
    if not hsym:
        os.makedirs(outdir, exist_ok=True); ok, out = cc(path, f'{outdir}/{addr}_head.obj', flags)
        if not ok: raise Left('head_does_not_compile')
        want = CP.retail_bytes(W).get(addr); secs, syms = coff(f'{outdir}/{addr}_head.obj'); c = []
        for s in syms.values():
            if s['sec'] > 0 and s['cls'] == 2 and s['typ'] == 0x20 and want:
                sc = secs[s['sec'] - 1]; raw = bytearray(sc['raw'])
                for ro, _, _ in sc['rel']: raw[ro:ro + 4] = b'\0\0\0\0'
                w = bytearray(want)
                for ro, _, _ in sc['rel']:
                    if ro - s['value'] >= 0: w[ro - s['value']:ro - s['value'] + 4] = b'\0\0\0\0'
                if bytes(raw[s['value']:s['value'] + len(w)]) == bytes(w[:len(want)]) and len(raw) - s['value'] >= len(want): c.append(s['name'])
        if len(c) != 1: raise Left('no_self_symbol', '%d head functions equal the oracle' % len(c))
        hsym = c[0]; info['head_sym_from'] = 'oracle bytes'
    if N(hsym) == N(sym): raise Left('already_spelt')
    info['head_sym'] = hsym
    h = parse_sym(hsym)
    if h: hcls, hname = h['cls'], h['name']
    else:
        mm = re.match(r'^[@_](\w+?)(?:@\d+)?$', hsym)
        if not mm: raise Left('head_symbol_unparsed')
        hcls, hname = '', mm.group(1)
    if '<' in hcls or '<' in d['cls']: raise Left('template_class')
    m = mask(head)
    fd = find_def(head, m, hcls.split('::')[-1], hname)
    if not fd: raise Left('definition_not_found', hname)
    if re.search(r'\btemplate\b', m[max(0, fd['start'] - 200):fd['start']].split('}')[-1]): raise Left('template_definition')
    body = head[fd['body'][0]:fd['body'][1] + 1]; mbody = m[fd['body'][0]:fd['body'][1] + 1]
    tcls = d['cls']; simple = tcls.split('::')[-1]
    os.makedirs(outdir, exist_ok=True); o = lambda n: f'{outdir}/{addr}_{n}'
    hobj = o('head.obj')
    ok, out = cc(path, hobj, flags)
    if not ok: raise Left('head_does_not_compile', '; '.join('%s %s' % e for e in allerrors(out)[:2]))
    # --- shape
    params = fd['params']
    if params == ['void']: params = []
    selfname = None; standin = hcls.split('::')[-1] if hcls else None
    if not hcls and not d['static']:
        fast = '__fastcall' in fd['head'] or hsym.startswith('@')
        mm = re.match(r'^(?:const\s+)?(?:struct\s+|class\s+)?([\w:]+)\s*(?:const\s*)?\*\s*(?:const\s+)?(\w+)$', params[0]) if params and fast else None
        if mm and mm.group(1) not in ('void', 'char', 'int', 'long') and 'unsigned' not in params[0]:
            standin, selfname = mm.group(1), mm.group(2); params = params[1:]
            if len(params) == len(d['params']) + 1: params = params[1:]      # the edx dummy of a fastcall-modelled thiscall
        else:                                         # no typed self: portable only when the body never touches the object
            standin = None
            if fast and params:
                sn = re.search(r'(\w+)\s*$', params[0]); sn = sn.group(1) if sn else ''
                if sn and sn not in KW and re.search(r'\b%s\b' % re.escape(sn), mbody[1:]): raise Left('shim_self_untyped', params[0])
                params = params[1:]
                if len(params) == len(d['params']) + 1: params = params[1:]
            info['untyped_self'] = True
    if len(params) != len(d['params']): raise Left('parameter_count', '%d shim v %d pdb' % (len(params), len(d['params'])))
    pnames = []
    for p in params:
        mm = re.search(r'(\w+)\s*(?:\[\s*\d*\s*\])?$', p); pnames.append(mm.group(1) if mm and mm.group(1) not in KW and not re.fullmatch(r'[\w:]+', p.strip()) else '')
    info['shape'] = 'stub_shim' if info.get('untyped_self') else 'free_shim' if selfname else ('static_free' if not hcls else ('local_model' if standin == simple else 'standin_member'))
    # --- stand-in field offsets (measured on the HEAD TU)
    if selfname: cand = list(dict.fromkeys(re.findall(r'\b%s\s*->\s*([A-Za-z_]\w*)\b(?!\s*\()' % re.escape(selfname), mbody)))
    elif standin: cand = [i for i in dict.fromkeys(re.findall(r'(?<![\w.>:])(?<!-> )([A-Za-z_]\w*)\b(?!\s*\()', mbody)) if i not in KW] + \
                         list(dict.fromkeys(re.findall(r'\bthis\s*->\s*([A-Za-z_]\w*)\b(?!\s*\()', mbody)))
    else: cand = []
    cand = list(dict.fromkeys(cand))
    soff = probe_offsets(head, lambda n: '((%s*)0)->%s' % (standin, n), cand, o('sprobe.cpp'), o('sprobe.obj'), flags) if cand and standin else {}
    if selfname and set(cand) - set(soff): raise Left('standin_field_unmeasured', ','.join(sorted(set(cand) - set(soff))))
    info['fields'] = len(soff)
    # --- preludes
    hdr = 'engine/%s.h' % simple
    if not os.path.exists(f'{W}/rebuild/include/{hdr}') and '::' in tcls and os.path.exists(f'{W}/rebuild/include/engine/' + tcls.replace('::', '_') + '.h'): hdr = 'engine/' + tcls.replace('::', '_') + '.h'   # (P3) namespaced headers
    if not os.path.exists(f'{W}/rebuild/include/{hdr}'): raise Left('no_shared_header', hdr)
    top, rest = top_block(head)
    pragmas = [l for l in top if re.match(r'\s*#\s*pragma\s+optimize', l)]
    comments = [l for l in top if l.strip().startswith('//')]
    own = [l.strip() for l in top if l.strip() and not l.strip().startswith('//') and 'pragma' not in l]
    pres = ([own] if any(hdr in l for l in own) else []) + mine_preludes(hdr, {rel}, maxpre, simple)
    if not pres: pres = [['#include "%s"' % hdr]]
    # local text kept: everything but the definition (and the stand-in class, when it is not the target's own name)
    resttxt = '\n'.join(rest); rm = mask(resttxt)
    fd2 = find_def(resttxt, rm, hcls.split('::')[-1], hname)
    if not fd2: raise Left('definition_in_top_block')
    local = resttxt[:fd2['start']] + resttxt[fd2['body'][1] + 1:]
    def drop_class(txt, name):
        sp = find_class(txt, mask(txt), name)
        return (txt[:sp[0]] + txt[sp[1]:], True) if sp else (txt, False)
    if standin: local, _ = drop_class(local, standin)
    if simple != standin: local, _ = drop_class(local, simple)
    optin = optin_name or 'FABLE_RETAIL_%s_AUTOPORT_%s' % (re.sub(r'\W', '', simple).upper(), addr.upper())
    sib = {}                                          # other decisions of the same class in the batch: name -> parsed symbol
    for s2 in siblings:
        q = parse_sym(s2)
        if q and q['cls'] == d['cls'] and s2 != sym: sib.setdefault(q['name'], (s2, q))
    sibdecl = []; cmap = {}; fixes = []
    hdr_orig = {}; tried = []; last = None
    def restore():
        for p, txt in hdr_orig.items(): open(p, 'w').write(txt)
        hdr_orig.clear()
    def add_optin(prel, extra_decl=''):
        """insert the guarded add-only block before the class's closing brace (found through the preprocessor)"""
        ptu = o('pp.cpp'); open(ptu, 'w').write('\n'.join(prel) + '\n')
        pp = cpp(ptu, flags); sp = class_span_in_cpp(pp, tcls)
        if not sp: raise Left('class_not_defined_under_prelude')
        f, ln, cbody, bases = sp
        introduce = False
        if d['virtual'] and not extra_decl:
            try: info['override'] = prove_override(pp, d, addr, prel, flags, o('x'))
            except Left as e:
                if e.reason != 'virtual_not_an_override': raise
                introduce = True                       # no base declares it: the class introduces the slot (EXTRA_RULES 2026-12-18, proven virtuals)
        if any(q['virtual'] for _, q in sibdecl): raise Left('virtual_sibling_declaration_refused')
        f = f.replace('\\\\', '/').replace('\\', '/')
        if re.match(r'^[a-zA-Z]:', f): f = subprocess.run(['winepath', '-u', f], capture_output=True, text=True, env=V.env()).stdout.strip() or f
        f = os.path.realpath(f)
        if not f.startswith(os.path.realpath(W) + '/rebuild/include/'): raise Left('class_defined_outside_shared_headers', f)
        rw = reserved.why_header(os.path.relpath(f, os.path.realpath(W)))
        if rw: raise Left('reserved_header', rw)
        L = open(f, errors='replace').read().split('\n')
        if f not in hdr_orig: hdr_orig[f] = '\n'.join(L)
        if not L[ln - 1].lstrip().startswith('}'): raise Left('class_close_not_at_line_start', '%s:%d' % (f, ln))
        acc = d['acc'] or 'public'
        new = ['    // row 0x%s: %s' % (addr.upper(), sym), '%s:' % acc, '    %s' % decl_text(d, pnames)] if not extra_decl else ['public:']
        for s2, q in (sibdecl if not extra_decl else []): new += ['%s:' % (q['acc'] or 'public'), '    %s   // %s (a callee of row 0x%s)' % (decl_text(q, [''] * len(q['params'])), s2, addr.upper())]
        new += ([extra_decl] if extra_decl else [])
        have = [i for i, l in enumerate(L) if l.strip() == '#ifdef %s' % optin]
        if have:                                      # the kit's block exists: add inside it (declarations already there are not repeated)
            e = next(i for i in range(have[0], len(L)) if L[i].strip() == '#endif')
            old = set(x.strip() for x in L[have[0]:e]); new = [x for k, x in enumerate(new) if x.strip() not in old or x.strip().endswith(':')]
            L[e:e] = new
        else:
            L[ln - 1:ln - 1] = ['#ifdef %s' % optin, '    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).'] + new + ['#endif']
        open(f, 'w').write('\n'.join(L))
        if introduce:
            try: info['virtual_proof'] = prove_new_virtual(prel, flags, d, addr, sym, optin, o('x'))
            except Left: restore(); raise
        return f, member_names(pp, tcls)
    sig = '%s%s::%s(%s)%s' % (d['ret'] + ' ' if d['ret'] else '', tcls, d['name'], ', '.join(('%s %s' % (t, n)).strip() for t, n in zip(d['params'], pnames)), ' const' if d['const'] else '')
    if fd.get('init'): sig += '\n    ' + fd['init']      # kept as written: base and member names must be the shared header's, else the compile refuses the row
    def rewrite(roff):
        """body on real members: stand-in field -> the header member measured at the same offset"""
        byoff = {}
        for n, v in roff.items(): byoff.setdefault(v, []).append(n)
        mp = {}; miss = []
        for n, v in soff.items():
            c = byoff.get(v)
            if not c: miss.append('%s@0x%X' % (n, v)); continue
            mp[n] = n if n in c else c[0]
        if miss: raise Left('no_member_at_offset', ','.join(miss))
        b = body; mb = mbody
        def sub(pat, fn):
            nonlocal b, mb
            outp = []; lastp = 0
            for x in re.finditer(pat, mb):
                outp.append(b[lastp:x.start()]); outp.append(fn(x)); lastp = x.end()
            outp.append(b[lastp:]); b = ''.join(outp); mb = mask(b)
        if selfname:
            sub(r'\b%s\s*->\s*([A-Za-z_]\w*)\b(?!\s*\()' % re.escape(selfname), lambda x: mp.get(x.group(1), x.group(1)))
            sub(r'\b%s\s*->\s*(?=[A-Za-z_]\w*\s*\()' % re.escape(selfname), lambda x: '')
            sub(r'\b%s\b' % re.escape(selfname), lambda x: 'this')
        else:
            ren = {k: v for k, v in mp.items() if k != v}
            if ren:
                sub(r'(?<![\w.>:])(?<!-> )\b(%s)\b(?!\s*\()' % '|'.join(map(re.escape, ren)), lambda x: ren[x.group(1)])
                sub(r'\bthis\s*->\s*(%s)\b(?!\s*\()' % '|'.join(map(re.escape, ren)), lambda x: 'this->' + ren[x.group(1)])   # explicit this->field
        if standin and standin != simple: sub(r'\b%s\b' % re.escape(standin), lambda x: tcls)
        for fx in fixes:                              # enum casts the PDB signature asks for (the stand-in used int)
            if fx[0] == 'ret': sub(r'\breturn\s+([^;]+);', lambda x: 'return (%s)(%s);' % (fx[1], b[x.start(1):x.end(1)]))
            else:
                for x in reversed(list(re.finditer(r'\b%s\s*\(' % re.escape(fx[1]), mb))):
                    e = match(mb, x.end() - 1, '(', ')'); args = split_top(b[x.end():e])
                    if e > 0 and len(args) >= fx[2]:
                        args[fx[2] - 1] = '(%s)(%s)' % (fx[3], args[fx[2] - 1]); b = b[:x.end()] + ', '.join(args) + b[e:]; mb = mask(b)
        return b
    result = None
    for pi, prel in enumerate(pres):
        for placement in (['top', 'late'] if pragmas else ['none']):
            loc = local; use_optin = False; roff = None; reason = None; sibdecl[:] = []; cmap.clear(); fixes[:] = []
            for it in range(14):
                defs = (['#define %s' % optin] if use_optin else [])
                pre_lines = comments + (pragmas if placement == 'top' else []) + defs + prel + (pragmas if placement == 'late' else [])
                try:
                    if roff is None and soff:
                        import hashlib
                        ck = f'{WORK}/autoport_cache/' + hashlib.sha1(('\n'.join([HEADREV, tcls, ' '.join(flags)] + prel)).encode()).hexdigest() + '.json'
                        if os.path.exists(ck):
                            cv = json.load(open(ck))
                            if 'left' in cv: raise Left(*cv['left'])
                            roff = cv['roff']; continue
                        if not use_optin:                       # the probe needs a member function to sit in: declare ours
                            hf, names = add_optin(defs + prel, '    static const int* __ap_probe();'); use_optin = True
                            defs = ['#define %s' % optin]
                            ptext = '\n'.join(defs + prel) + '\n'
                            roff = probe_offsets(ptext, lambda n: '((%s*)0)->%s' % (tcls, n), names, o('rprobe.cpp'), o('rprobe.obj'), flags,
                                                 wrap=('const int* %s::__ap_probe() {\n' % tcls, 'return __ap_t; }\n'))
                            restore(); use_optin = False
                            os.makedirs(os.path.dirname(ck), exist_ok=True); json.dump({'roff': roff}, open(ck, 'w'))
                            continue
                    newbody = rewrite(roff or {})
                except Left as e:
                    reason = (e.reason, e.detail); restore()
                    if roff is None and soff and e.reason in ('class_not_defined_under_prelude', 'probe_compile', 'class_close_not_at_line_start', 'class_defined_outside_shared_headers'):
                        os.makedirs(os.path.dirname(ck), exist_ok=True); json.dump({'left': [e.reason, e.detail]}, open(ck, 'w'))
                    break
                text = '\n'.join(pre_lines) + '\n' + loc.rstrip('\n') + '\n\n' + sig + '\n' + newbody + '\n'
                text = re.sub(r'\n{4,}', '\n\n\n', text)
                open(path, 'w').write(text)
                ok, out = cc(path, o('new.obj'), flags)
                if ok: break
                es = allerrors(out); fixed = False
                for c, msg in es:
                    mm = re.match(r"'(?:[\w:]*::)?(\w+)'\s*:\s*'?(?:class|struct|union|enum)'? type redefinition", msg) if c == 'C2011' else None
                    if mm:
                        loc, did = drop_class(loc, mm.group(1))
                        if did: fixed = True; break
                    mm = re.match(r"'(?:[\w:]*::)?(\w+)'\s*:\s*template class has already been defined", msg) if c == 'C2953' else None   # TOOL-5a: a row-local template the shared header chain already supplies
                    if mm:
                        loc, did = drop_class(loc, mm.group(1))
                        if did: fixed = True; break
                    mm = re.match(r"'(\w+)'\s*:\s*(?:identifier not found|is not a member of|undeclared identifier)", msg) if c in ('C3861', 'C2039', 'C2065') else None
                    if mm and mm.group(1) in sib and sib[mm.group(1)] not in sibdecl:
                        sibdecl.append(sib[mm.group(1)]); restore()
                        try: add_optin(prel); use_optin = True; fixed = True
                        except Left as e: reason = (e.reason, e.detail)
                        break
                    mm = re.match(r"'(?:[\w:]*::)?(\w+)' : cannot convert parameter (\d+) from '(?:const )?(?:int|long|unsigned long|unsigned int)' to '(\w+)'", msg) if c == 'C2664' else None
                    if mm and ('arg', mm.group(1), int(mm.group(2)), mm.group(3)) not in fixes:
                        fixes.append(('arg', mm.group(1), int(mm.group(2)), mm.group(3))); fixed = True; break
                    mm = re.match(r"'return' : cannot convert from '(?:const )?(?:int|long|unsigned long|unsigned int)' to '(\w+)'", msg) if c == 'C2440' else None
                    if mm and ('ret', mm.group(1)) not in fixes:
                        fixes.append(('ret', mm.group(1))); fixed = True; break
                    if c in ('C2039', 'C2511', 'C2509', 'C2556', 'C2373', 'C2248') and d['name'] in msg and not use_optin:
                        try: add_optin(prel); use_optin = True; fixed = True
                        except Left as e: reason = (e.reason, e.detail)
                        break
                if not fixed:
                    if os.environ.get('AP_ERRLOG') and not reason:
                        with open(os.environ['AP_ERRLOG'], 'a') as _f: _f.write(json.dumps(dict(addr=addr, errors=es[:60])) + '\n')
                    reason = reason or ('compile', '; '.join('%s %s' % e for e in es[:3])[:300]); break
            else: reason = ('compile_fix_loop', '')
            if reason is None:
                mapf = []
                if sibdecl:                           # callee pairs: the head object's spelling of each sibling callee -> its decision
                    hs = [s['name'] for s in coff(hobj)[1].values()]
                    with open(o('map.tsv'), 'w') as fh:
                        fh.write('old\tnew\n')
                        for s2, q in sibdecl:
                            for x in hs:
                                if x.startswith('?%s@' % q['name']) and x != s2: fh.write('%s\t%s\n' % (x, s2)); cmap[x] = s2
                    mapf = [o('map.tsv')]
                r = subprocess.run([sys.executable, LT + '/coordinator/kit/leafeq.py', '--retail-addr', addr, hobj, o('new.obj'), hsym, sym] + mapf, capture_output=True, text=True)
                verdict = (r.stdout.strip().splitlines() or ['?'])[-1]
                if 'PASS' in verdict and 'FAIL' not in verdict and use_optin:
                    sz = []
                    for dd in ([], ['#define %s' % optin]):
                        open(o('sz.cpp'), 'w').write('\n'.join(dd + prel) + '\nextern const int __ap_sz;\nextern const int __ap_sz = sizeof(%s);\n' % tcls)
                        okz, _ = cc(o('sz.cpp'), o('sz.obj'), flags)
                        v = list(probe_values(o('sz.obj'), '__ap_sz').values()) if okz else []
                        sz.append(struct.unpack_from('<i', v[0], 0)[0] if v else None)
                    if sz[0] is None or sz[0] != sz[1]: verdict = 'FAIL'; r = subprocess.CompletedProcess([], 1, 'opt-in changes sizeof(%s): %s' % (tcls, sz), '')
                    info['sizeof'] = sz
                if 'PASS' in verdict and 'FAIL' not in verdict:
                    result = dict(prelude=pi, placement=placement, optin=use_optin, callee_map=cmap, header=[os.path.relpath(p, W) for p in hdr_orig]); break
                reason = ('optin_changes_sizeof' if 'changes sizeof' in r.stdout else 'leaf_differs', (r.stdout + r.stderr).strip().replace('\n', ' | ')[-300:])
            tried.append((pi, placement) + reason); last = reason
            open(path, 'w').write(head); restore()
            if reason[0] in ('no_member_at_offset', 'class_not_defined_under_prelude', 'probe_compile', 'class_close_not_at_line_start') and placement != 'none': break   # placement cannot change it
        if result: break
    info['variants'] = len(tried) + (1 if result else 0); info['compiles'] = NCC[0]; info['secs'] = round(time.time() - t0, 1)
    if not result:
        order = ['leaf_differs', 'compile', 'no_member_at_offset']
        best = sorted(tried, key=lambda q: order.index(q[2]) if q[2] in order else 9)[0] if tried else (0, '', 'no_prelude', '')
        info.update(status='LEFT', reason=best[2], detail=best[3], tried=[q[2] for q in tried]); return info
    info.update(status='PORTED', **result)
    info['head_headers'] = {os.path.relpath(p, W): True for p in hdr_orig}
    if not keep:
        open(o('new.cpp'), 'w').write(open(path).read()); open(path, 'w').write(head)
        for p, txt in list(hdr_orig.items()):
            open(o('hdr_' + os.path.basename(p)), 'w').write(open(p).read())
        restore()
    return info

if __name__ == '__main__':
    a = sys.argv[1].lower(); sym = sys.argv[2]; out = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else f'{WORK}/autoport_out'
    mp = int(sys.argv[sys.argv.index('--max-preludes') + 1]) if '--max-preludes' in sys.argv else 6
    sibs = [l.split('\t')[1].strip() for l in open(sys.argv[sys.argv.index('--siblings') + 1]) if '\t' in l] if '--siblings' in sys.argv else []
    on = sys.argv[sys.argv.index('--optin') + 1] if '--optin' in sys.argv else None
    try: r = port(a, sym, out, mp, '--keep' in sys.argv, sibs, on)
    except Left as e: r = dict(addr=a, sym=sym, status='LEFT', reason=e.reason, detail=e.detail, compiles=NCC[0])
    print(json.dumps(r))
