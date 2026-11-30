#!/usr/bin/env python3
"""sr489.py <out dir> <spec.tsv>: NF489 self-retype generator (the SELF_EDIT_CLASSES signature_unique route, pilot).
spec.tsv columns: unit, address, role (self | caller), old symbol, new symbol, change, position, new_type, source path.
  change: ptr2ref (T* -> T&), cv_add (T* -> const T*, T& -> const T&), cv_drop (const T& -> T&, const T* -> T*), int (a scalar type
  replaced by new_type, e.g. `unsigned long`); position: p<k> (0-based parameter) or ret.
For each source the clang JSON AST (the NF438 precheck flags) locates every main-file FunctionDecl / CXXMethodDecl whose mangledName is
the OLD symbol (clang's MS mangling; the gate is VC7.1's object), and edits:
  - the declaration and the definition: the parameter's (or the return) type text, by the change rule;
  - ptr2ref, the self's body: every use of the parameter: `*p` -> `p`, `p->m` -> `p.m`, any other use `p` -> `(&p)`;
  - ptr2ref, a caller's call argument: `&x` -> `x`, else `*x` / `*(expr)`;
  - a full mangled `// Leaf:` equal to the old symbol becomes the new one; one `// Naming (NF489 sr489)` line after the header comments.
A source with no main-file declaration of the old symbol, a declaration only in a header, a macro location, a ret ptr2ref, or a use
the rules do not cover is declined (reason in <out>/RESIDUE.tsv). Writes <out>/rows/<addr>.cpp and <out>/PLAN.tsv. Generate only:
the proof is the gates (objgate ALL_EQ under exactly old -> new, the self grading the new symbol, census NONE outside the unit)."""
import sys, os, re, json, csv, subprocess
R = '/home/user/FableDecomp'; S = os.environ.get('S', '')
ARGS = ['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
        '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include',
        '-fsyntax-only', '-Xclang', '-ast-dump=json']
out, specf = sys.argv[1:3]; os.makedirs(out + '/rows', exist_ok=True)
spec = [r for r in csv.reader(open(specf), delimiter='\t') if r and not r[0].startswith('#')]
plan, resid = [], []
def locate(src, old):
    p = subprocess.run(ARGS + [src], capture_output=True)
    errs = [l for l in p.stderr.decode('utf-8', 'replace').splitlines() if ' error: ' in l]
    j = json.loads(p.stdout); cur = [None]; res = dict(fns=[], refs=[], calls=[], errs=errs)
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
            f = dict(id=n['id'], r=r, main=r['locok'] and r['ok'], params=ps, body=None, node=n); res['fns'].append(f); ids[n['id']] = f
            pset.update(x['id'] for x in ps)
        for c in n.get('inner', []) or []:
            if c: walk(c, par + [n])
        if k == 'CompoundStmt' and par and par[-1].get('id') in ids: ids[par[-1]['id']]['body'] = r
        if k == 'DeclRefExpr' and (n.get('referencedDecl') or {}).get('id') in pset: res['refs'].append((n, par[:]))
        if k in ('CallExpr', 'CXXMemberCallExpr'): res['calls'].append(n)
    walk(j, [])
    return res, ids
def callee_id(n):
    c = (n.get('inner') or [None])[0]
    while c and c.get('kind') in ('ImplicitCastExpr', 'ParenExpr'): c = (c.get('inner') or [None])[0]
    if not c: return None
    if c.get('kind') == 'MemberExpr': return c.get('referencedMemberDecl')
    if c.get('kind') == 'DeclRefExpr': return (c.get('referencedDecl') or {}).get('id')
    return None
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
    if change == 'ptr2ref':
        i = t.rfind('*'); return None if i < 0 else t[:i] + '&' + t[i + 1:]
    if change == 'cv_add': return 'const ' + t if not re.match(r'\s*const\b', t) else None
    if change == 'cv_drop':
        t2 = re.sub(r'\bconst\s+', '', t, count=1) if re.search(r'\bconst\s+', t) else re.sub(r'\s*\bconst\b', '', t, count=1)
        return t2 if t2 != t else None
    if change == 'int': return nt
    return None
for unit, a, role, old, new, change, pos, nt, src in spec:
    text = open(src, encoding='utf-8').read(); edits = []; why = []
    try: res, ids = locate(src, old)
    except Exception as e: resid.append((unit, a, role, 'locator: %s' % e)); continue
    fns = res['fns']
    if not fns: why.append('no declaration of the old symbol (clang mangledName)')
    if any(not f['main'] for f in fns): why.append('a declaration outside the row file (header): no header changes')
    if change == 'ptr2ref' and pos == 'ret': why.append('ret ptr2ref is not a pilot shape')
    if not why:
        for f in fns:
            if pos == 'ret':
                sp = ret_span(text, f)
                if not sp: why.append('return type text not found'); break
            else:
                k = int(pos[1:])
                if k >= len(f['params']): why.append('parameter %d missing' % k); break
                sp = param_span(text, f['params'][k])
                if not sp: why.append('parameter text not found'); break
            t0 = text[sp[0]:sp[1]]; t1 = newtype(t0, change, nt)
            if t1 is None: why.append('type text %r does not fit %s' % (t0, change)); break
            edits.append((sp[0], sp[1], t1, 'type'))
            if change == 'ptr2ref' and f['body'] and pos != 'ret':
                pid = f['params'][int(pos[1:])]['id']; pname = f['params'][int(pos[1:])].get('name')
                for n, par in res['refs']:
                    if (n.get('referencedDecl') or {}).get('id') != pid: continue
                    r = n['_r']
                    if not r['ok']: why.append('parameter use in a macro'); break
                    q = [x for x in par if x.get('kind') not in ('ImplicitCastExpr', 'ParenExpr')]
                    up = q[-1] if q else {}
                    if up.get('kind') == 'UnaryOperator' and up.get('opcode') == '*':
                        ub = up['_r']['b']
                        if text[ub] != '*': why.append('deref text'); break
                        edits.append((ub, ub + 1, '', 'deref'))
                    elif up.get('kind') == 'MemberExpr' and up.get('isArrow'):
                        m = re.match(r'\s*->', text[r['e']:])
                        if not m: why.append('arrow text'); break
                        edits.append((r['e'], r['e'] + m.end(), '.', 'arrow'))
                    else: edits.append((r['b'], r['e'], '(&%s)' % pname, 'addr'))
        if change == 'ptr2ref' and pos != 'ret' and not why:
            fid = {f['id'] for f in fns}
            for c in res['calls']:
                if callee_id(c) not in fid: continue
                args = [x for x in (c.get('inner') or [])[1:]]
                k = int(pos[1:])
                if k >= len(args): why.append('call argument %d missing' % k); break
                ar = args[k]['_r']
                if not ar['ok']: why.append('call argument in a macro'); break
                at = text[ar['b']:ar['e']]
                m = re.match(r'^\s*&\s*(.*)$', at, re.S)
                rep = m.group(1) if m else ('*' + at if re.match(r'^[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*)*$', at) else '*(' + at + ')')
                edits.append((ar['b'], ar['e'], rep, 'arg'))
    if why: resid.append((unit, a, role, '; '.join(why))); continue
    edits.sort(key=lambda x: -x[0])
    for i in range(1, len(edits)):
        if edits[i][1] > edits[i - 1][0]: why.append('overlapping edits'); break
    if why: resid.append((unit, a, role, '; '.join(why))); continue
    for b, e, t, _ in edits: text = text[:b] + t + text[e:]
    text = re.sub(r'^(// Leaf:\s*)' + re.escape(old) + r'\s*$', lambda m: m.group(1) + new, text, flags=re.M)
    note = '// Naming (NF489 sr489): %s %s -> %s (%s %s; %s)\n' % ('self' if role == 'self' else 'callee', old, new, change, pos,
            'SELF_EDIT_CLASSES signature_unique: the one PDB overload' if role == 'self' else 'unit with the self 0x%s' % unit.upper())
    lines = text.split('\n'); i = 0
    while i < len(lines) and lines[i].startswith('//'): i += 1
    lines.insert(i, note.rstrip('\n')); text = '\n'.join(lines)
    open(out + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(text)
    plan.append((unit, a, role, old, new, change, pos, str(len(edits)), ','.join(sorted({x[3] for x in edits}))))
with open(out + '/PLAN.tsv', 'w') as o:
    o.write('unit\taddress\trole\told\tnew\tchange\tposition\tedits\tkinds\n' + ''.join('\t'.join(p) + '\n' for p in plan))
with open(out + '/RESIDUE.tsv', 'w') as o:
    o.write('unit\taddress\trole\treason\n' + ''.join('\t'.join(p) + '\n' for p in resid))
print('generated', len(plan), 'declined', len(resid))
for p in resid: print('  DECLINE', *p)
