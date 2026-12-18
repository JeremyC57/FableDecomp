#!/usr/bin/env python3
"""brebind.py: binder declaration port of one landed row (pipeline5 hport, PLAN6 route R2).

  brebind.py ROW X P [X P ...] [--target ADDR] [--out DIR] [--keep]

ROW is the binder row's address, each X a decorated spelling the row binds today (object truth), P the PDB spelling its target takes.
The row's calls of X are rebound to P and the row is proven: its HEAD object and its new object must be equal under the rename X -> P
(coordinator/objeq_rename.py: every byte, every relocation, every other symbol unchanged). Nothing is guessed: the declaration text comes
from the demangled P alone. One JSON line: {"row","status":"PORTED"|"LEFT","reason","detail",...}. With a failure the tree is
restored; --keep leaves a proven edit in the worktree (FABLE_ROOT, a scratch worktree).

It extends naming_batch/agent_tools/nf490/rebind480.py (libclang caller rebinds, rulings r2 / r3, NF438 q1 friend form) to the cases that
generator screens out:
  DTOR     P is ??1Q: a free `Q_dtor(p)` / member `p->real_dtor()` stand-in becomes the qualified call `p->Q::~Q()` (no virtual dispatch).
  FREE->M  X is a free function taking the object first, P a member: `f(p, a)` -> `p->Q::M(a)`; P static: `Q::M(a)`.
  MODEL    Q is the row's own local model and Q has NO shared header: the declaration is added inside it under P's access, with a
           friend line per outside caller. With a shared header the row is LEFT `local_model_of_a_header_class` (coordinator ruling
           2026-12-18: declarations go to a local model only where no shared header exists).
  HEADER   Q comes from an included shared header that lacks P: a guarded add-only opt-in block (never a virtual: owner 2026-12-18).
  BODILESS Q is declared nowhere and has no shared header: a bodiless `class Q { ... };` (r3). With a shared header the row is LEFT
           `needs_shared_header_include` (the header policy refuses a local model there).
Needs libclang (python `clang.cindex`; FABLE_PYLIB = a directory holding the `clang` package, FABLE_LIBCLANG = the .so)."""
import os, re, sys, json, subprocess, time
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); import p5cfg   # noqa: E402
p5cfg.export_env()
W = p5cfg.ROOT; WORK = p5cfg.WORK
LT = f'{W}/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, f'{W}/tools/decomp_pipeline'); sys.path.insert(0, LT + '/naming_batch'); sys.path.insert(0, LT + '/coordinator')
if os.environ.get('FABLE_PYLIB'): sys.path.insert(0, os.environ['FABLE_PYLIB'])
import clang.cindex as ci   # noqa: E402
if not ci.Config.loaded:
    ci.Config.set_library_file(os.environ.get('FABLE_LIBCLANG') or '/usr/lib/llvm-18/lib/libclang-18.so.1')
import census_pairs as CP   # noqa: E402
K = ci.CursorKind
SCALAR = r'(unsigned |signed )?(__int64|long long|long|int|short|char)|bool|float|double'   # __int64 -> unsigned __int64 is a scalar conversion (P2, 2026-12-18)

class Left(Exception):
    def __init__(s, reason, detail=''): s.reason = reason; s.detail = detail

def undname(syms):
    out = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True).stdout; d = {}
    for b in out.strip().split('\n\n'):
        l = b.split('\n')
        if len(l) >= 2 and 'error' not in l[1]: d[l[0]] = l[1]
    return d
def split_top(s):
    out, dep, cur = [], 0, ''
    for ch in s:
        if ch in '<(': dep += 1
        elif ch in '>)': dep -= 1
        if ch == ',' and dep == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out
def parse_dem(d):
    """demangled text -> dict(access, storage, ret, cc, scope [..], name, params [..], const, kind) or None"""
    m = re.match(r'^(?:(public|protected|private): )?(?:(virtual|static) )?(.*?)\b(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$', d)
    if not m: return None
    acc, sto, ret, cc, rest = m.groups(); dep = 0; cut = None
    for i, ch in enumerate(rest):
        if ch == '<': dep += 1
        elif ch == '>': dep -= 1
        elif ch == '(' and dep == 0: cut = i; break
    if cut is None: return None
    mt = re.match(r'^\((.*)\)( const)?$', rest[cut:])
    if not mt: return None
    parts = re.split(r'::(?![^<]*>)', rest[:cut]); name = parts[-1]; scope = parts[:-1]
    kind = 'dtor' if name.startswith('~') else 'ctor' if scope and name == scope[-1] else 'operator' if name.startswith('operator') else 'func'
    return dict(access=acc, storage=sto, ret=ret.strip(), cc=cc, scope=scope, name=name, kind=kind, const=bool(mt.group(2)),
                params=[] if mt.group(1) in ('void', '') else split_top(mt.group(1)))
def cty(t):
    t = re.sub(r'\b(class|struct|union|enum) ', '', t).replace('>>', '> >').replace('>>', '> >')
    return re.sub(r'\s*([*&])', r'\1', t).strip()
def base_of(t): return re.sub(r'\b(const|volatile)\b', '', cty(t)).replace('*', '').replace('&', '').strip()
def named_types(texts):
    """[(keyword, qualified name, is template)] for every `class X` / `struct X` / `enum X` the demangled type texts name"""
    out = []
    for t in texts:
        for m in re.finditer(r'\b(class|struct|union|enum) ((?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)(<)?', t):
            if (m.group(1), m.group(2), bool(m.group(3))) not in out: out.append((m.group(1), m.group(2), bool(m.group(3))))
    return out
_HDEFS = {}
def header_class_defs(root=None):
    """{'ns::Class': [header paths relative to rebuild/include]}: every class / struct DEFINITION (a body, not a forward declaration) at
    namespace scope in any rebuild/include header (P3, coordinator 2026-12-18: hport found only engine/<Class>.h and so declared
    CEngineTextureMorphSet (engine/CEngineTextureMorph.h) and NEnvironmentInternal::CEnvironmentThemeSetDay
    (engine/CEnvironmentThemeResourcePallette.h) row-local). Comments and string literals are skipped; namespaces are tracked by brace depth."""
    inc = (root or W) + '/rebuild/include'
    if inc in _HDEFS: return _HDEFS[inc]
    out = {}
    tok = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#[^\n]*(?:\\\n[^\n]*)*'
                     r'|\bnamespace\s+([A-Za-z_]\w*)\s*\{|\b(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?((?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)\s*(?:final\s*)?(?::[^;{()]*)?\{|[{}]', re.S | re.M)
    for dp, dn, fn in os.walk(inc):
        if os.path.relpath(dp, inc).replace(os.sep, '/') == '.': dn[:] = [d for d in dn if d != 'candidates']   # (coordinator 2026-12-18) candidates/ holds per-row helper headers, not shared class definitions (CCharString in build_number_compiled.h); a clash with one fails the compile, never lands
        dn.sort()
        for f in sorted(fn):
            if not f.endswith(('.h', '.hpp', '.inl')): continue
            path = os.path.join(dp, f); rel = os.path.relpath(path, inc).replace(os.sep, '/')
            try: txt = open(path, encoding='utf-8', errors='replace').read()
            except OSError: continue
            stack = []
            for m in tok.finditer(txt):
                s = m.group(0)
                if m.group(1): stack.append(('ns', m.group(1)))
                elif m.group(2):
                    if all(k == 'ns' for k, _ in stack):
                        q = '::'.join([n for _, n in stack] + [m.group(2)])
                        if rel not in out.setdefault(q, []): out[q].append(rel)
                    stack.append(('cls', m.group(2)))
                elif s == '{': stack.append(('blk', ''))
                elif s == '}':
                    if stack: stack.pop()
    _HDEFS[inc] = out; return out

def shared_header(scope, root=None):
    """the shared header of class `scope` ([ns.., Class]) or None: verify_and_land's SHARED_HEADER_DIRS reading plus the namespaced forms
    first, then the one rebuild/include header that defines exactly that class in exactly that namespace (header_class_defs). Two headers
    defining it: Left shared_header_ambiguous (never a row-local declaration beside a shared definition)."""
    simple = scope[-1]; r = root or W
    for h in ('engine/%s.h' % simple, 'libpk/%s.h' % simple, 'engine/%s.h' % '_'.join(scope), 'engine/NPlayerGui_%s.h' % simple):
        if os.path.exists(f'{r}/rebuild/include/{h}'): return h
    hs = header_class_defs(r).get('::'.join(scope), [])
    if len(hs) > 1: raise Left('shared_header_ambiguous', '::'.join(scope) + ' in ' + ' '.join(hs))
    return hs[0] if hs else None

def clang_args():
    vc = os.environ.get('FABLE_VC71', '')
    return ['-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-w',
            '-Xclang', '-fno-wchar', '-ferror-limit=0', '-I' + W + '/rebuild/include'] + (['-isystem', vc + '/include'] if vc else [])
def nspath(c):
    out = []; p = c.semantic_parent
    while p is not None and p.kind != K.TRANSLATION_UNIT: out.append((p.kind, p.spelling)); p = p.semantic_parent
    return out[::-1]
def mangled(c):
    try: return c.mangled_name or ''
    except Exception: return ''

def plan(src, pairs, taddr='', phase='all'):
    """-> (new text, info). pairs: [(X, P)]. Raises Left."""
    data = open(src, 'rb').read(); text = data.decode('utf-8', 'replace')
    if data != text.encode('utf-8') or len(data) != len(text): raise Left('row_not_ascii')   # clang offsets are bytes
    D = undname([x for p in pairs for x in p])
    tu = ci.Index.create().parse(src, args=clang_args())
    rsrc = os.path.realpath(src)
    infile = lambda c: bool(c.location.file) and os.path.realpath(c.location.file.name) == rsrc
    declared = {}; qdefs = {}; fdefs = []; decls = {}
    for c in tu.cursor.walk_preorder():
        k = c.kind
        if k in (K.CLASS_DECL, K.STRUCT_DECL, K.UNION_DECL, K.ENUM_DECL, K.TYPEDEF_DECL, K.CLASS_TEMPLATE) and c.spelling:
            q = '::'.join([n for _, n in nspath(c)] + [c.spelling]); o = c.extent.start.offset if infile(c) else -1
            declared[q] = min(declared.get(q, o), o)
            if k in (K.CLASS_DECL, K.STRUCT_DECL) and c.is_definition(): qdefs.setdefault(q, []).append(c)
        if k in (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR):
            mn = mangled(c)
            if mn: decls.setdefault(mn, []).append(c)
            if c.is_definition() and infile(c): fdefs.append(c)
    edits = []; info = dict(modes=[], decls=[]); fwd = []; headers = {}; optin_defs = []
    def enclosing(off):
        enc = [f for f in fdefs if f.extent.start.offset <= off < f.extent.end.offset]
        return max(enc, key=lambda f: f.extent.start.offset) if enc else None
    tops = sorted((c.extent.start.offset, c.extent.end.offset) for c in tu.cursor.get_children() if infile(c))
    def top_start(off):
        s = [a for a, b in tops if a <= off < b]
        return s[0] if s else None
    def need_types(pp, at):
        """forward declarations for the types P names that the TU has not declared before offset `at`"""
        out = []
        for kw, qn, tmpl in named_types(pp['params'] + [pp['ret']]):
            if qn in declared and declared[qn] < at: continue
            if qn.startswith('std::'): raise Left('type_not_declared', qn)
            if tmpl: raise Left('template_type_not_declared', qn)
            parts = qn.split('::')
            if any('::'.join(parts[:i]) in qdefs or shared_header(parts[:i]) for i in range(1, len(parts))): raise Left('nested_type_not_declared', qn)
            if kw == 'union': raise Left('type_not_declared', qn)
            fd = '%s %s;' % (kw, parts[-1])
            for n in reversed(parts[:-1]): fd = 'namespace %s { %s }' % (n, fd)
            if fd not in out: out.append(fd)
        return out
    for X, P in pairs:
        dp = D.get(P); pp = parse_dem(dp) if dp else None
        if not pp: raise Left('target_not_parsed', P)
        if pp['kind'] in ('ctor', 'operator') or P.startswith('??$') or '<' in pp['name']:
            raise Left('target_%s' % ('template' if '<' in pp['name'] or P.startswith('??$') else pp['kind']), P)
        if any('<' in s for s in pp['scope']): raise Left('target_template_class', P)
        if any(s.startswith('`') for s in pp['scope']): raise Left('target_anonymous_namespace', P)
        Q = '::'.join(pp['scope']); mode = 'FREE' if not pp['scope'] else 'STATIC' if pp['storage'] == 'static' else 'MEMBER'
        callers = []; first = 0
        xd = decls.get(X) if phase != 'decl' else None
        if phase == 'decl': pass
        elif not xd: raise Left('standin_declaration_not_found', X)
        if phase != 'decl' and any(c.is_definition() for c in xd): raise Left('standin_has_a_body_in_the_row', X)
        xdecl = xd[0] if xd else None
        xmember = bool(xdecl) and xdecl.kind in (K.CXX_METHOD, K.DESTRUCTOR) and not xdecl.is_static_method()
        xparams = [a.type.spelling for a in xdecl.get_arguments()] if xdecl else []
        calls = [c for c in tu.cursor.walk_preorder() if infile(c) and c.kind == K.CALL_EXPR and c.referenced is not None and mangled(c.referenced) == X] if xdecl else []
        cr = []
        for c in calls:
            ch = list(c.get_children())
            if ch: cr.append((ch[0].extent.start.offset, ch[0].extent.end.offset))
        for c in tu.cursor.walk_preorder():
            if infile(c) and c.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and c.referenced is not None and mangled(c.referenced) == X:
                if not any(a <= c.extent.start.offset and c.extent.end.offset <= b for a, b in cr): raise Left('non_call_reference', X)
        if not calls and phase != 'decl': raise Left('no_call_site', X)
        if mode == 'FREE' and pp['cc'] == '__thiscall': raise Left('target_calling_convention', P)
        np_, nx = len(pp['params']), len(xparams)
        first = min([c.extent.start.offset for c in calls] or [0])
        for c in calls:
            ch = list(c.get_children())
            if not ch: raise Left('call_without_callee')
            callee = ch[0]; ce = (callee.extent.start.offset, callee.extent.end.offset); ctext = text[ce[0]:ce[1]]
            args = [(a.extent.start.offset, a.extent.end.offset) for a in c.get_arguments()]
            if any(a == b for a, b in args): raise Left('default_argument_call')
            f = enclosing(c.extent.start.offset)
            if f is None: raise Left('call_outside_a_function')
            callers.append(f)
            def base_expr():
                m = [x for x in callee.walk_preorder() if x.kind == K.MEMBER_REF_EXPR and x.referenced is not None and mangled(x.referenced) == X]
                if not m: raise Left('member_call_shape', ctext[:40])
                bs = list(m[0].get_children())
                if not bs or bs[0].extent.start.offset == bs[0].extent.end.offset:
                    if not re.match(r'^(?:\w+\s*::\s*)*~?\s*\w+$', ctext.strip()): raise Left('implicit_this_callee_text', ctext[:40])
                    return 'this'
                b = bs[0]; bt = text[b.extent.start.offset:b.extent.end.offset]; rest = text[b.extent.end.offset:ce[1]]
                mm = re.match(r'^\s*(->|\.)', rest)
                if not mm: raise Left('member_call_shape', rest[:40])
                if mm.group(1) == '->': return bt if re.match(r'^\w+$', bt.strip()) else '(%s)' % bt
                return '&(%s)' % bt
            shift = 0
            if mode == 'MEMBER':
                if xmember: obj = base_expr(); k = nx
                else:
                    if not args: raise Left('free_standin_has_no_object_argument', X)
                    obj = '(%s)' % text[args[0][0]:args[0][1]]; shift = 1; k = nx - 1
                    if k == np_ + 1 and re.fullmatch(r'(unsigned )?(int|long)', xparams[1]): shift = 2; k -= 1   # the edx dummy of a fastcall-modelled thiscall
                if k != np_: raise Left('parameter_count', '%d stand-in v %d pdb' % (k, np_))
                nm = '~' + pp['scope'][-1] if pp['kind'] == 'dtor' else pp['name']
                new = 'reinterpret_cast<%s%s*>(%s)->%s::%s' % ('const ' if pp['const'] else '', Q, obj, Q, nm)
                if shift:        # f(p, [edx,] a, b) -> p->Q::M(a, b)
                    end = args[shift][0] if len(args) > shift else c.extent.end.offset - 1
                    edits.append((ce[0], end, new + '('))
                else: edits.append((ce[0], ce[1], new))
            else:
                if xmember: raise Left('static_v_nonstatic', X)
                if nx != np_: raise Left('parameter_count', '%d stand-in v %d pdb' % (nx, np_))
                edits.append((ce[0], ce[1], '::' + (Q + '::' if Q else '') + pp['name']))
            for i, (po, pn) in enumerate(zip(xparams[shift:], pp['params'])):
                a0, a1 = args[i + shift]; at = text[a0:a1]; co, cn = cty(po), cty(pn)
                if co == cn: continue
                if co.endswith('*') and cn.endswith('&'):
                    edits.append((a0, a1, ('*(%s)' % at) if base_of(co) == base_of(cn) else '*reinterpret_cast<%s*>(%s)' % (cn[:-1], at)))
                elif co.endswith('*') and cn.endswith('*'): edits.append((a0, a1, 'reinterpret_cast<%s>(%s)' % (cn, at)))
                elif co.endswith('&') and cn.endswith('&'):
                    if base_of(co) != base_of(cn): edits.append((a0, a1, '*reinterpret_cast<%s*>(&(%s))' % (cn[:-1], at)))
                elif co.endswith(('*', '&')) or cn.endswith(('*', '&')): raise Left('parameter_shape', '%s -> %s' % (co, cn))
                elif pn.startswith('enum ') or re.fullmatch(SCALAR, cn): edits.append((a0, a1, '(%s)(%s)' % (cn, at)))
                else: raise Left('by_value_class_parameter', '%s -> %s' % (co, cn))
            ro, rn = cty(xdecl.result_type.spelling), cty(pp['ret'])
            if pp['kind'] != 'dtor' and ro != rn and ro != 'void':
                e0, e1 = c.extent.start.offset, c.extent.end.offset
                if ro.endswith('*') and rn.endswith('*'): edits += [(e1, e1, ')'), (e0, e0, 'reinterpret_cast<%s>(' % ro)]
                elif ro.endswith('*') and rn.endswith('&'): edits += [(e1, e1, ')'), (e0, e0, '(&' if base_of(ro) == base_of(rn) else 'reinterpret_cast<%s>(&' % ro)]
                elif ro.endswith('&') and rn.endswith('&'): edits += [(e1, e1, '))'), (e0, e0, '(*reinterpret_cast<%s*>(&' % ro[:-1])]
                elif ro.endswith(('*', '&')) or rn.endswith(('*', '&')) or rn == 'void': raise Left('return_shape', '%s -> %s' % (ro, rn))
                elif re.fullmatch(SCALAR, ro) or xdecl.result_type.get_canonical().kind == ci.TypeKind.ENUM: edits += [(e1, e1, ')'), (e0, e0, '(%s)(' % ro)]
                else: raise Left('by_value_class_return', '%s -> %s' % (ro, rn))
        # --- the declaration of P
        ps = ', '.join(cty(p) for p in pp['params']); note = '   // 0x%s (PDB spelling %s)' % (taddr.upper(), P)
        info['modes'].append(mode)
        if phase == 'calls': info['decls'].append('pending'); continue
        if P in decls: info['decls'].append('declared'); continue
        at = top_start(first)
        if mode == 'FREE':
            proto = '%s %s %s(%s);' % (cty(pp['ret']), pp['cc'], pp['name'], ps)
            for n in reversed(pp['scope']): proto = 'namespace %s { %s }' % (n, proto)
            if at is None: raise Left('call_not_in_a_top_level_declaration')
            fwd.append((at, need_types(pp, at) + [proto + note])); info['decls'].append('prototype'); continue
        simple = pp['scope'][-1]; sh = shared_header(pp['scope'])
        if pp['kind'] == 'dtor': decl = '%s~%s();' % ('virtual ' if pp['storage'] == 'virtual' else '', simple)
        else: decl = '%s%s %s(%s)%s;' % ((pp['storage'] + ' ') if pp['storage'] else '', cty(pp['ret']), pp['name'], ps, ' const' if pp['const'] else '')
        acc = pp['access'] or 'public'
        qd = qdefs.get(Q, [])
        def friends(qcur):
            out = []; pre = []
            if acc == 'public': return out, pre
            for f in callers:
                if f.kind not in (K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR): raise Left('friend_not_possible', 'free caller of a non-public member')
                C = f.semantic_parent
                if C.kind not in (K.CLASS_DECL, K.STRUCT_DECL) or any(k != K.NAMESPACE for k, _ in nspath(C)): raise Left('friend_not_possible', 'caller class is nested or a template')
                cq = '::'.join([n for _, n in nspath(C)] + [C.spelling])
                if cq == Q: continue
                key = 'struct' if C.kind == K.STRUCT_DECL else 'class'
                if declared.get(cq, 1 << 60) > qcur.extent.start.offset:
                    fd = '%s %s;' % (key, C.spelling)
                    for n in reversed([n for _, n in nspath(C)]): fd = 'namespace %s { %s }' % (n, fd)
                    if fd not in pre: pre.append(fd)
                fl = 'friend %s ::%s;' % (key, cq)
                if fl not in out: out.append(fl)
            return out, pre
        local = [c for c in qd if infile(c)]
        if local:
            if phase == 'decl': raise Left('local_model_survives_the_include', Q)
            if sh: raise Left('local_model_of_a_header_class', sh)
            if len(qd) != 1: raise Left('class_defined_more_than_once', Q)
            qc = local[0]; close = qc.extent.end.offset - 1
            if text[close] != '}': raise Left('class_close_not_found', Q)
            if pp['storage'] == 'virtual' and not any(m.is_virtual_method() for m in qc.get_children() if m.kind in (K.CXX_METHOD, K.DESTRUCTOR)):
                raise Left('virtual_on_a_model_without_virtuals', Q)
            fr, pre = friends(qc)
            edits.append((close, close, '\n%s: %s%s\n' % (acc, decl, note) + ''.join('    %s\n' % f for f in fr)))
            pre = need_types(pp, qc.extent.start.offset) + pre
            if pre:
                a2 = top_start(qc.extent.start.offset)
                if a2 is None: raise Left('class_not_top_level', Q)
                fwd.append((a2, pre))
            info['decls'].append('model'); continue
        if qd:                                      # defined by an included header that lacks P
            if pp['storage'] == 'virtual': raise Left('virtual_optin_refused', 'a virtual enters a shared header only as a proven override (owner 2026-12-18)')
            if friends(qd[0])[0]: raise Left('nonpublic_member_of_a_header_class', 'the caller is not a member of %s' % Q)
            qc = qd[0]; hf = os.path.realpath(qc.location.file.name)
            if not hf.startswith(os.path.realpath(W) + '/rebuild/include/'): raise Left('class_defined_outside_shared_headers', hf)
            # types P names that the header chain has not declared (or only the row declares, after the include): forward-declared
            # under the same guard in front of the class, class key from the PDB mangling; only when the type lives in Q's own scope
            ofwd = []
            for kw, qn, t in named_types(pp['params'] + [pp['ret']]):
                if declared.get(qn) == -1: continue
                tp = qn.split('::')
                if t or kw in ('enum', 'union') or tp[0] == 'std' or tp[:-1] != pp['scope'][:-1]: raise Left('optin_type_not_declared', kw + ' ' + qn)
                ofwd.append('%s %s;' % (kw, tp[-1]))
            optin = 'FABLE_RETAIL_%s_HPORT_%s' % (re.sub(r'\W', '', simple).upper(), taddr.upper())
            headers.setdefault(hf, []).append((qc.extent.end.line, optin, acc, decl, P, qc.extent.start.line, ofwd))
            if optin not in optin_defs: optin_defs.append(optin)
            info['decls'].append('optin'); continue
        if sh: raise Left('needs_shared_header_include' if phase != 'decl' else 'class_not_defined_under_prelude', sh)
        if Q in declared and declared[Q] == -1: raise Left('class_declared_only_in_a_header', Q)
        if any('::'.join(pp['scope'][:i]) in qdefs or shared_header(pp['scope'][:i]) for i in range(1, len(pp['scope']))): raise Left('nested_class_not_defined', Q)
        if at is None: raise Left('call_not_in_a_top_level_declaration')
        if acc != 'public': raise Left('nonpublic_member_of_a_bodiless_class', Q)
        cls = 'class %s { public: %s };' % (simple, decl)
        for n in reversed(pp['scope'][:-1]): cls = 'namespace %s { %s }' % (n, cls)
        fwd.append((at, need_types(pp, at) + [cls + note + ' bodiless declaration: the class has no shared header yet'])); info['decls'].append('bodiless')
    for at, lines in fwd: edits.append((at, at, ''.join(l + '\n' for l in lines)))
    spans = sorted([(a, b) for a, b, _ in edits if b > a])
    if any(spans[i][1] > spans[i + 1][0] for i in range(len(spans) - 1)): raise Left('overlapping_edits')
    out = text
    for a, b, new in sorted(edits, key=lambda e: (-e[0], -e[1])): out = out[:a] + new + out[b:]
    if optin_defs:
        L = out.split('\n'); i = 0
        while i < len(L) and (L[i].strip().startswith('//') or not L[i].strip()): i += 1
        L[i:i] = ['#define %s' % o for o in optin_defs]; out = '\n'.join(L)
    info['headers'] = headers; info['n_edits'] = len(edits)
    return out, info

def apply_headers(headers):
    """guarded add-only blocks before each class's closing brace -> {path: original text}"""
    orig = {}
    for hf, items in headers.items():
        t = open(hf, errors='replace').read(); orig[hf] = t; L = t.split('\n')
        for ln, optin, acc, decl, P, l0, ofwd in sorted(items, key=lambda x: -x[0]):
            if not L[ln - 1].lstrip().startswith('}'):
                for p, tt in orig.items(): open(p, 'w').write(tt)
                raise Left('class_close_not_at_line_start', '%s:%d' % (hf, ln))
            L[ln - 1:ln - 1] = ['#ifdef %s' % optin, '    // hport opt-in (add-only, off by default): the retail declaration this header lacks (PDB spelling %s).' % P,
                                '%s:' % acc, '    %s' % decl, '#endif']
            if ofwd:
                if not re.match(r'(class|struct)\b', L[l0 - 1]):
                    for p, tt in orig.items(): open(p, 'w').write(tt)
                    raise Left('class_start_not_at_line_start', '%s:%d' % (hf, l0))
                L[l0 - 1:l0 - 1] = ['#ifdef %s' % optin, ' '.join(ofwd) + '   // hport: types the opt-in declaration names', '#endif']
        open(hf, 'w').write('\n'.join(L))
    return orig

def with_header(path, rel, text, hdr, pairs, taddr, flags, o):
    """The class of P has a shared header the row does not include (or the row carries its own model of that class). Phase 1 rebinds
    the calls on the HEAD text; then the header is included under a prelude mined from landed includers (autoport.mine_preludes) and
    the row's local definitions that the header chain supplies are dropped (the class's own model first, then per cl C2011 / C2953);
    phase 2 finds P's declaration in that header chain or adds the guarded opt-in. The whole-object proof in port() decides."""
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'autoport')); import autoport as AP
    t1, i1 = plan(path, pairs, taddr, 'calls')
    D = undname([p for _, p in pairs]); simple = parse_dem(D[pairs[0][1]])['scope'][-1]
    pres = AP.mine_preludes(hdr, {rel}, int(os.environ.get('HPORT_PRELUDES', '3')), simple) or [['#include "%s"' % hdr]]
    last = Left('needs_shared_header_include', hdr)
    for prel in pres:
        L = t1.split('\n'); i = 0
        while i < len(L) and (L[i].strip().startswith('//') or not L[i].strip()): i += 1
        have = {l.strip() for l in L}
        t2 = '\n'.join(L[:i] + [l for l in prel if l.strip() not in have] + L[i:])
        sp = AP.find_class(t2, AP.mask(t2), simple)
        if sp: t2 = t2[:sp[0]] + t2[sp[1]:]
        out = ''
        for _ in range(12):
            open(path, 'w', newline='').write(t2)
            ok, out = cc(path, o('inc.obj'), flags)
            if ok: break
            m = re.search(r"error C(?:2011|2953)\s*:\s*'(?:[\w:]*::)?(\w+)'", out)
            sp = AP.find_class(t2, AP.mask(t2), m.group(1)) if m else None
            if not sp: break
            t2 = t2[:sp[0]] + t2[sp[1]:]
        if os.path.exists(o('inc.obj')): os.unlink(o('inc.obj'))
        try:
            open(path, 'w', newline='').write(t2)
            t3, i2 = plan(path, pairs, taddr, 'decl')
            i2['modes'] = i1['modes']; i2['n_edits'] += i1['n_edits']; return t3, i2
        except Left as e2:
            last = Left('header_include: ' + e2.reason, (str(e2.detail) + ' | ' + '; '.join(l.split('error ')[-1] for l in out.splitlines() if ' error ' in l)[:220])[:300])
    raise last

def cc(src, obj, flags):
    r = subprocess.run([sys.executable, '-I', LT + '/c32x/fx/cc.py', src, obj] + flags, capture_output=True, text=True)
    return r.returncode == 0 and os.path.exists(obj), r.stdout

def port(row, pairs, taddr='', outdir=None, keep=False, plan_only=False):
    t0 = time.time(); info = dict(row=row, pairs=pairs, target=taddr)
    kv = CP.catalog(W).get(row)
    if not kv: raise Left('no_catalog_row')
    flags = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3', 'none')]
    rel = 'rebuild/src/compiled/' + kv['Source'].replace('\\', '/'); path = f'{W}/{rel}'; info['file'] = rel
    outdir = outdir or f'{WORK}/hport_out'; os.makedirs(outdir, exist_ok=True); o = lambda n: f'{outdir}/{row}_{n}'
    head = open(path, 'rb').read()
    try: new_text, pi = plan(path, pairs, taddr)
    except Left as e:
        if e.reason not in ('needs_shared_header_include', 'local_model_of_a_header_class') or plan_only or os.environ.get('HPORT_NO_INCLUDE'): raise
        ok, out = cc(path, o('head.obj'), flags)
        if not ok: raise Left('head_does_not_compile')
        try: new_text, pi = with_header(path, rel, head.decode('utf-8', 'replace'), e.detail, pairs, taddr, flags, o)
        finally: open(path, 'wb').write(head)
        info['included'] = e.detail
    info.update(modes=pi['modes'], decls=pi['decls'], n_edits=pi['n_edits'])
    if plan_only: info.update(status='PLANNED'); return info
    ok, out = cc(path, o('head.obj'), flags)
    if not ok: raise Left('head_does_not_compile')
    horig = apply_headers(pi['headers'])
    try:
        open(path, 'w', newline='').write(new_text)
        ok, out = cc(path, o('new.obj'), flags)
        if not ok: raise Left('compile', '; '.join(l for l in out.splitlines() if 'error' in l)[:300])
        with open(o('map.tsv'), 'w') as fh: fh.write('old\tnew\n' + ''.join('%s\t%s\n' % p for p in pairs))
        r = subprocess.run([sys.executable, LT + '/coordinator/objeq_rename.py', o('head.obj'), o('new.obj'), o('map.tsv')], capture_output=True, text=True)
        if 'OBJEQ_RENAME PASS' not in r.stdout: raise Left('object_differs', ' | '.join(r.stdout.strip().splitlines()[-3:])[:300])
    except BaseException:   # any failure (not only a Left refusal) restores the row and headers, so no partial edit reaches a kit
        open(path, 'wb').write(head)
        for p, t in horig.items(): open(p, 'w').write(t)
        raise
    info.update(status='PORTED', headers=[os.path.relpath(p, W) for p in horig], secs=round(time.time() - t0, 1))
    if not keep:
        open(o('new.cpp'), 'w').write(new_text); open(path, 'wb').write(head)
        for p, t in horig.items():
            open(o('hdr_' + os.path.basename(p)), 'w').write(open(p).read()); open(p, 'w').write(t)
    for n in ('head.obj', 'new.obj'):
        if os.path.exists(o(n)): os.unlink(o(n))
    return info

def run(row, pairs, tgt='', out=None, keep=False, plan_only=False):
    try: return port(row, pairs, tgt.lower(), out, keep, plan_only)
    except Left as e: return dict(row=row, pairs=pairs, target=tgt, status='LEFT', reason=e.reason, detail=e.detail)
    except Exception as e: return dict(row=row, pairs=pairs, target=tgt, status='LEFT', reason='crash', detail=repr(e)[:300])

if __name__ == '__main__':
    av = list(sys.argv[1:])
    def opt(n):
        if n in av:
            i = av.index(n); v = av[i + 1]; del av[i:i + 2]; return v
    out = opt('--out'); tgt = opt('--target') or ''; jobs = opt('--jobs'); keep = '--keep' in av; po = '--plan' in av
    av = [a for a in av if a not in ('--keep', '--plan')]
    if jobs:      # one line per binder row: owner <TAB> target <TAB> P <TAB> X [X ...]   (no shell quoting of decorated names)
        for l in open(jobs).read().splitlines():
            q = l.split('\t')
            if len(q) >= 4: print(json.dumps(run(q[0].lower(), [(x, q[2]) for x in q[3].split()], q[1], out, keep, po)), flush=True)
    else:
        print(json.dumps(run(av[0].lower(), [(av[i], av[i + 1]) for i in range(1, len(av) - 1, 2)], tgt, out, keep, po)))
