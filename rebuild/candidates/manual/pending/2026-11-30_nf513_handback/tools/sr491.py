#!/usr/bin/env python3
"""sr491.py <out dir> <spec.tsv>: NF491 self-retype generator = NF489 sr489.py plus:
  (1) each source is parsed with ITS OWN catalog CompilerFlags (the spec line's address; role `test` takes none, as vland's /Od test
      compile): /Gr -> `-msse2 -Xclang -fdefault-calling-conv=fastcall` (clang applies a fastcall default only with sse2), /Gz -> stdcall,
      /TC -> `-x c`, /GR- -> -fno-rtti, /MD -> -D_DLL -D_MT, else -D_USE_ANSI_CPP (verify_and_land ROW_DEFINES); -fcxx-exceptions always
      (VC7.1 accepts try / throw without /EHsc);
  (2) ptr2ref holds (R489-3, NF317 Q4), each a decline with its reason: a use of the parameter under a PointerToBoolean cast, `!p`, `==` /
      `!=` against a null constant (an identity compare with another pointer is kept as `(&p)`), `p` on the left of `=` / a compound assignment, `++` / `--`, an ArraySubscriptExpr, pointer `+` / `-`, `&p`, a default argument;
      a caller argument that is a null constant (NullToPointer cast, literal 0, a cast of 0); a non-call reference to the old member;
  (3) several spec lines on ONE source (a caller of two units, a multi-position row) are applied in one pass on the original text;
      overlapping edits decline every line of that source;
  (4) the note line reads `// Naming (NF491 sr491)`.
spec.tsv columns: unit, address, role (self | caller), old symbol, new symbol, change, position, new_type, source path.
  change: ptr2ref (T* -> T&), cv_add, cv_drop, int (scalar replaced by new_type); position: p<k> (0-based parameter) or ret.
Generate only: the proof is the gates. Writes <out>/rows/<addr>.cpp, <out>/PLAN.tsv, <out>/RESIDUE.tsv."""
import sys, os, re, json, csv, subprocess, collections
R = '/home/user/FableDecomp'; S = os.environ.get('S', '')
BASE = ['clang', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
        '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include',
        '-fsyntax-only', '-Xclang', '-ast-dump=json']
_cat = None
def catflags(a):
    global _cat
    if _cat is None:
        _cat = {}
        t = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
        for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}", t, re.S):
            b = m.group(1); ad = re.search(r"Address = '([0-9a-f]{8})'", b); f = re.search(r"CompilerFlags = '([^']*)'", b)
            if ad: _cat[ad.group(1)] = f.group(1).split() if f else []
    return _cat.get(a, [])
def clang_args(flags, role):
    fl = [] if role == 'test' else flags
    lang = ['-x', 'c'] if '/TC' in fl else ['-x', 'c++', '-fcxx-exceptions', '-fexceptions']
    x = []
    if '/Gr' in fl: x += ['-msse2', '-Xclang', '-fdefault-calling-conv=fastcall']
    if '/Gz' in fl: x += ['-Xclang', '-fdefault-calling-conv=stdcall']
    if '/GR-' in fl: x += ['-fno-rtti']
    if role != 'test':
        x += ['-D_DLL', '-D_MT'] if any(f in ('/MD', '/MDd') for f in fl) else ['-D_USE_ANSI_CPP']
    return BASE[:1] + lang + BASE[1:] + x
def locate(src, old, args, ident):
    p = subprocess.run(args + [src], capture_output=True)
    errs = [l for l in p.stderr.decode('utf-8', 'replace').splitlines() if ' error: ' in l]
    j = json.loads(p.stdout); cur = [None]; res = dict(fns=[], refs=[], calls=[], frefs=[], errs=errs)
    def lf(L):
        if not L: return (None, False)
        if 'spellingLoc' in L or 'expansionLoc' in L:
            lf(L.get('spellingLoc')); e = lf(L.get('expansionLoc')); return (e[0], False)
        if 'file' in L: cur[0] = L['file']
        return (L.get('offset'), cur[0] == src) if 'offset' in L else (None, False)
    def rng(n):
        lo = lf(n.get('loc')); r = n.get('range') or {}; b = lf(r.get('begin')); e = lf(r.get('end'))
        tl = (r.get('end') or {}).get('tokLen', 0)
        return dict(loc=lo[0], locok=lo[1], b=b[0], e=(e[0] + tl) if e[0] is not None else None, ok=b[1] and e[1])
    ids = {}; pset = set()
    def walk(n, par):
        k = n.get('kind'); r = rng(n); n['_r'] = r
        if k in ('FunctionDecl', 'CXXMethodDecl') and n.get('mangledName') == old:
            ps = [c for c in n.get('inner', []) if c.get('kind') == 'ParmVarDecl']
            f = dict(id=n['id'], r=r, main=r['locok'] and r['ok'], params=ps, body=None, node=n, top=(par[1] if len(par) > 1 else n)); res['fns'].append(f); ids[n['id']] = f
            pset.update(x['id'] for x in ps)
        for c in n.get('inner', []) or []:
            if c: walk(c, par + [n])
        if k == 'CompoundStmt' and par and par[-1].get('id') in ids: ids[par[-1]['id']]['body'] = r
        if k == 'DeclRefExpr' and (n.get('referencedDecl') or {}).get('id') in pset: res['refs'].append((n, par[:]))
        if k in ('DeclRefExpr', 'MemberExpr'): res['frefs'].append((n, par[:]))
        if k in ('CallExpr', 'CXXMemberCallExpr'): res['calls'].append(n)
        if k == 'CXXRecordDecl' and n.get('name'): res.setdefault('records', set()).add(n['name'])
    walk(j, [])
    return res, ids
def callee_node(n):
    c = (n.get('inner') or [None])[0]
    while c and c.get('kind') in ('ImplicitCastExpr', 'ParenExpr'): c = (c.get('inner') or [None])[0]
    return c
def callee_id(n):
    c = callee_node(n)
    if not c: return None
    if c.get('kind') == 'MemberExpr': return c.get('referencedMemberDecl')
    if c.get('kind') == 'DeclRefExpr': return (c.get('referencedDecl') or {}).get('id')
    return None
def is_null(n):
    while n and n.get('kind') in ('ImplicitCastExpr', 'ParenExpr', 'CStyleCastExpr', 'CXXStaticCastExpr', 'CXXReinterpretCastExpr'):
        if n.get('castKind') in ('NullToPointer', 'NullToMemberPointer'): return True
        n = (n.get('inner') or [None])[0]
    return bool(n) and (n.get('kind') in ('CXXNullPtrLiteralExpr', 'GNUNullExpr') or (n.get('kind') == 'IntegerLiteral' and n.get('value') == '0'))
SPEC = r'(?:virtual|static|inline|explicit|__forceinline|FABLE_FORCEINLINE|__declspec\([^)]*\))'
CC = r'(?:__thiscall|__cdecl|__stdcall|__fastcall|FABLE_FASTCALL|FABLE_THISCALL|FABLE_STDCALL|FABLE_CDECL)'
def ret_span(text, f):
    b, lo = f['r']['b'], f['r']['loc']; seg = text[b:lo]
    m = re.match(r'^((?:\s*' + SPEC + r'\s+)*)(.*?)(\s*(?:' + CC + r'\s+)?(?:[A-Za-z_]\w*\s*::\s*)*~?)$', seg, re.S)
    if not m or not m.group(2).strip(): return None
    return (b + len(m.group(1)), b + len(m.group(1)) + len(m.group(2)))
def param_span(text, pv):
    r = pv['_r']; b = r['b']; e = r['loc'] if pv.get('name') else r['e']
    if b is None or e is None or not r['ok']: return None
    t = text[b:e]; return (b, b + len(t.rstrip()))
def newtype(t, change, nt):
    if change in ('ptr2ref', 'ptr2cref'):
        i = t.rfind('*')
        if i < 0: return None
        r = t[:i] + '&' + t[i + 1:]
        if change == 'ptr2cref':   # pointer -> const reference (the PDB adds the referee const): both piloted families at one position
            if re.match(r'\s*const\b', r) or re.search(r'\bconst\s*&', r): return None
            r = 'const ' + r
        return r
    if change == 'cv_add': return 'const ' + t if not re.match(r'\s*const\b', t) else None
    if change == 'cv_drop':
        t2 = re.sub(r'\bconst\s+', '', t, count=1) if re.search(r'\bconst\s+', t) else re.sub(r'\s*\bconst\b', '', t, count=1)
        return t2 if t2 != t else None
    if change == 'int': return nt
    if change == 'cls': return nt.split('|')[0]   # R489-3 class pilot: the PDB class type, declared by a forward declaration only
    return None
ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}
def use_kind(n, par):
    """classify one use of the pointer parameter: (kind, node) with kind deref / arrow / other, or ('HOLD', reason)."""
    child = n
    for up in reversed(par):
        k = up.get('kind')
        if k == 'ParenExpr': child = up; continue
        if k == 'ImplicitCastExpr':
            if up.get('castKind') == 'PointerToBoolean': return ('HOLD', 'null test (PointerToBoolean)')
            child = up; continue
        if k == 'UnaryOperator':
            op = up.get('opcode')
            if op == '*': return ('deref', up)
            if op == '!': return ('HOLD', 'null test (!p)')
            if op in ('++', '--'): return ('HOLD', 'reassigned (%s)' % op)
            if op == '&': return ('HOLD', 'address of the parameter (&p)')
            return ('other', None)
        if k == 'MemberExpr':
            return ('arrow', up) if up.get('isArrow') else ('other', None)
        if k == 'ArraySubscriptExpr': return ('HOLD', 'indexed (p[i])')
        if k in ('BinaryOperator', 'CompoundAssignOperator'):
            op = up.get('opcode'); first = (up.get('inner') or [None])[0]
            if op in ('==', '!='):
                oth = [x for x in (up.get('inner') or []) if x is not child]
                if any(is_null(x) for x in oth): return ('HOLD', 'null test (%s 0)' % op)
                return ('other', None)   # identity compare with another pointer: `(&p)` keeps it
            if op in ('+', '-'): return ('HOLD', 'pointer arithmetic (%s)' % op)
            if op in ASSIGN and first is child: return ('HOLD', 'reassigned (%s)' % op)
            return ('other', None)
        return ('other', None)
    return ('other', None)
def main():
    global plan, resid
    out, specf = sys.argv[1:3]; os.makedirs(out + '/rows', exist_ok=True)
    spec = [r for r in csv.reader(open(specf), delimiter='\t') if r and not r[0].startswith('#')]
    plan, resid = [], []
    bysrc = collections.OrderedDict()
    for r in spec: bysrc.setdefault(r[8], []).append(r)
    for src, lines in bysrc.items():
        text0 = open(src, encoding='utf-8').read(); alled = []; okl = []; bad = False
        for unit, a, role, old, new, change, pos, nt, _ in lines:
            edits = []; why = []
            args = clang_args(catflags(a), role); ident = (re.match(r'\?([^@?]+)@', old) or re.match(r'(.*)', old)).group(1)
            try: res, ids = locate(src, old, args, ident)
            except Exception as e: resid.append((unit, a, role, 'locator: %s' % e)); bad = True; continue
            text = text0; fns = res['fns']
            if not fns: why.append('no declaration of the old symbol (clang mangledName, row flags %s)' % ' '.join(catflags(a)))
            if any(not f['main'] for f in fns): why.append('a declaration outside the row file (header): no header changes')
            if change in ('ptr2ref', 'ptr2cref') and pos == 'ret': why.append('ret ptr2ref is not a pilot shape')
            if not why:
                for f in fns:
                    if pos == 'ret':
                        sp = ret_span(text, f)
                        if not sp: why.append('return type text not found'); break
                    else:
                        k = int(pos[1:])
                        if k >= len(f['params']): why.append('parameter %d missing' % k); break
                        pv = f['params'][k]
                        if change in ('ptr2ref', 'ptr2cref') and pv.get('init'):
                            why.append('default argument on the pointer parameter'); break
                        sp = param_span(text, pv)
                        if not sp: why.append('parameter text not found'); break
                    t0 = text[sp[0]:sp[1]]; t1 = newtype(t0, change, nt)
                    if t1 is None: why.append('type text %r does not fit %s' % (t0, change)); break
                    edits.append((sp[0], sp[1], t1, 'type'))
                    if change == 'cls' and role != 'self': why.append('class pilot: units of one only'); break
                    if change == 'cls' and f['body'] and pos != 'ret':
                        pid = f['params'][int(pos[1:])]['id']
                        for n, par in res['refs']:
                            if (n.get('referencedDecl') or {}).get('id') != pid: continue
                            kd, up = use_kind(n, par)
                            if kd in ('arrow', 'deref') or (kd == 'other' and any(x.get('kind') == 'MemberExpr' for x in par[-3:])):
                                why.append('class pilot hold: row code reaches into the type (%s)' % kd); break
                        if why: break
                    if change == 'cls' and not why and '|' in nt:
                        fw = nt.split('|', 1)[1]; cname = re.findall(r'class\s+(\w+)\s*;|struct\s+(\w+)\s*;', fw)
                        cname = [x or y for x, y in cname][-1] if cname else None
                        if cname and (fw.startswith('namespace') or cname not in res.get('records', set())) and not any(x[3] == 'fwd' for x in edits):
                            tb = f['top']['_r']['b']
                            if tb is None: why.append('class pilot: no top-level declaration offset'); break
                            ls = text.rfind('\n', 0, tb) + 1
                            edits.append((ls, ls, fw + '   // R489-3 class pilot: the PDB class by forward declaration only\n', 'fwd'))
                    if change in ('ptr2ref', 'ptr2cref') and f['body'] and pos != 'ret':
                        pid = f['params'][int(pos[1:])]['id']; pname = f['params'][int(pos[1:])].get('name')
                        for n, par in res['refs']:
                            if (n.get('referencedDecl') or {}).get('id') != pid: continue
                            r = n['_r']
                            if not r['ok']: why.append('parameter use in a macro'); break
                            kd, up = use_kind(n, par)
                            if kd == 'HOLD': why.append('ptr2ref hold: ' + up); break
                            if kd == 'deref':
                                ub = up['_r']['b']
                                if text[ub] != '*': why.append('deref text'); break
                                edits.append((ub, ub + 1, '', 'deref'))
                            elif kd == 'arrow':
                                m = re.match(r'\s*->', text[r['e']:])
                                if not m: why.append('arrow text'); break
                                edits.append((r['e'], r['e'] + m.end(), '.', 'arrow'))
                            else: edits.append((r['b'], r['e'], '(&%s)' % pname, 'addr'))
                        if why: break
                if change in ('ptr2ref', 'ptr2cref') and pos != 'ret' and not why:
                    fid = {f['id'] for f in fns}; callees = set()
                    for c in res['calls']:
                        if callee_id(c) not in fid: continue
                        callees.add(id(callee_node(c)))
                        cargs = [x for x in (c.get('inner') or [])[1:]]
                        k = int(pos[1:])
                        if k >= len(cargs): why.append('call argument %d missing' % k); break
                        if is_null(cargs[k]): why.append('ptr2ref hold: a caller passes a null constant'); break
                        ar = cargs[k]['_r']
                        if not ar['ok']: why.append('call argument in a macro'); break
                        at = text[ar['b']:ar['e']]
                        m = re.match(r'^\s*&\s*(.*)$', at, re.S)
                        rep = m.group(1) if m else ('*' + at if re.match(r'^[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*)*$', at) else '*(' + at + ')')
                        edits.append((ar['b'], ar['e'], rep, 'arg'))
                    if not why:
                        for n, par in res['frefs']:
                            rid = n.get('referencedMemberDecl') if n.get('kind') == 'MemberExpr' else (n.get('referencedDecl') or {}).get('id')
                            if rid in fid and id(n) not in callees: why.append('non-call reference to the old member'); break
            if why: resid.append((unit, a, role, '; '.join(why))); bad = True; continue
            alled += [(b, e, t, k, old, new) for b, e, t, k in edits]; okl.append((unit, a, role, old, new, change, pos, edits))
        if bad:
            for unit, a, role, old, new, change, pos, edits in okl: resid.append((unit, a, role, 'another spec line on this source declined'))
            continue
        alled = sorted(set(alled), key=lambda x: -x[0])
        if any(alled[i][1] > alled[i - 1][0] for i in range(1, len(alled))):
            for unit, a, role, *_ in okl: resid.append((unit, a, role, 'overlapping edits'))
            continue
        text = text0
        for b, e, t, *_ in alled: text = text[:b] + t + text[e:]
        notes = []
        for unit, a, role, old, new, change, pos, edits in okl:
            text = re.sub(r'^(// Leaf:\s*)' + re.escape(old) + r'\s*$', lambda m: m.group(1) + new, text, flags=re.M)
            notes.append('// Naming (NF491 sr491): %s %s -> %s (%s %s; %s)' % ('self' if role == 'self' else 'callee', old, new, change, pos,
                         'SELF_EDIT_CLASSES signature_unique: the one PDB overload' if role == 'self' else 'unit with the self 0x%s' % unit.upper()))
        L = text.split('\n'); i = 0
        while i < len(L) and L[i].startswith('//'): i += 1
        L[i:i] = notes; text = '\n'.join(L)
        a0 = okl[0][1]
        open(out + '/rows/%s.cpp' % a0, 'w', encoding='utf-8').write(text)
        for unit, a, role, old, new, change, pos, edits in okl:
            plan.append((unit, a, role, old, new, change, pos, str(len(edits)), ','.join(sorted({x[3] for x in edits}))))
    with open(out + '/PLAN.tsv', 'w') as o:
        o.write('unit\taddress\trole\told\tnew\tchange\tposition\tedits\tkinds\n' + ''.join('\t'.join(p) + '\n' for p in plan))
    with open(out + '/RESIDUE.tsv', 'w') as o:
        o.write('unit\taddress\trole\treason\n' + ''.join('\t'.join(p) + '\n' for p in resid))
    print('generated', len(plan), 'declined', len(resid))
    for p in resid: print('  DECLINE', *p)

if __name__ == "__main__": main()