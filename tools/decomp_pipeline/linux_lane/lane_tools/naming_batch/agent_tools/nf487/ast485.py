#!/usr/bin/env python3
"""ast485.py <out.jsonl> <rows...>: NF485 = ast481.py plus (1) `-Wno-address-of-temporary` (an MSVC-accepted extension clang makes a
default error) and (2) clang errors that are MSVC-only strictness (`deleted function ... cannot override a non-deleted function`) are
moved from errs to msvc_errs, so the locator output is used; the row precheck then goes the NF300 D1 / NF305 Q2 route (cl /Zs, the same
clang error on HEAD). Original docstring:
ast481.py <out.jsonl> <rows...>: NF481 locator (replaces NF438's libclang ast438.py; the clang Python bindings are not installed on
this lane and installing them was refused). Runs `clang -fsyntax-only -Xclang -ast-dump=json` (the NF438 precheck flags) on each caller
row's landed source and records, for every wrong spelling of that row in work/classified.tsv:
  decls: every main-file declaration whose clang mangledName is the wrong spelling (kind, name, offsets, has body, the enclosing
         record / namespace chain with their offsets);
  refs:  every main-file DeclRefExpr / MemberExpr naming one of those declarations (offsets of the expression, of the member name, of
         the base; whether the base is an arrow), and the enclosing CallExpr / CXXMemberCallExpr offsets with its argument offsets;
  errs:  clang error lines.
JSON locations omit `file` when it is unchanged, so the current file is tracked in document order (loc, range.begin, range.end, and the
spellingLoc / expansionLoc inside them). Offsets are byte offsets into the row file. Macro expansions are recorded as not editable."""
import sys, os, json, subprocess, re, csv
R = '/home/user/FableDecomp'; S = os.environ.get('S', '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad')
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARGS = ['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
        '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include', '-fsyntax-only', '-Xclang', '-ast-dump=json']
want = {}; SRC = {}; PW = {}; QN = {}
for l in list(csv.reader(open(os.environ.get('CLASSIFIED', A + '/work/classified.tsv')), delimiter='\t'))[1:]:
    want.setdefault(l[0], {})[l[6]] = l[2]; SRC[l[0]] = l[10]; PW.setdefault(l[0], set()).add(l[7])
    QN.setdefault(l[0], set()).update(re.findall(r'(\w+)::', l[9].split('(')[0]))
out = open(sys.argv[1], 'a'); rows = sys.argv[2:]
for a in rows:
    src = R + '/rebuild/src/compiled/' + SRC[a]
    p = subprocess.run(ARGS + [src], capture_output=True)
    errs = [l for l in p.stderr.decode('utf-8', 'replace').splitlines() if ' error: ' in l][:20]
    MSVC_ONLY = re.compile(r'cannot override a non-deleted function|overridden virtual function is here|address of a temporary')
    msvc_errs = [l for l in errs if MSVC_ONLY.search(l)]; errs = [l for l in errs if not MSVC_ONLY.search(l)]
    try: j = json.loads(p.stdout)
    except Exception as e: out.write(json.dumps(dict(row=a, src=src, errs=errs + ['JSON: %s' % e])) + '\n'); out.flush(); continue
    cur = [None]
    def locfix(L):
        """-> (offset or None, editable) for a location dict; updates the current file"""
        if not L: return (None, False)
        if 'spellingLoc' in L or 'expansionLoc' in L:
            s = locfix(L.get('spellingLoc')); e = locfix(L.get('expansionLoc'))
            return (e[0], False)
        if 'file' in L: cur[0] = L['file']
        return (L.get('offset'), cur[0] == src) if 'offset' in L else (None, False)
    def rng(n):
        lo = locfix(n.get('loc')); r = n.get('range') or {}
        b = locfix(r.get('begin')); e = locfix(r.get('end'))
        tl = (r.get('end') or {}).get('tokLen', 0) if isinstance(r.get('end'), dict) else 0
        ok = b[1] and e[1]
        return dict(loc=lo[0], b=b[0], e=(e[0] + tl) if e[0] is not None else None, ok=ok, locok=lo[1])
    decls, refs, idinfo, recs, calls_all, pdecls, qrecs = [], [], {}, [], [], [], []
    W = want.get(a, {})
    def walk(n, chain, calls, fn=None):
        k = n.get('kind'); r = rng(n); n['_r'] = r
        if k in ('FunctionDecl', 'CXXMethodDecl', 'CXXConstructorDecl', 'CXXDestructorDecl', 'FunctionTemplateDecl') and r['locok']:
            bodies = [c for c in (n.get('inner') or []) if c.get('kind') == 'CompoundStmt']
            fn = dict(kind=k, name=n.get('name'), mangled=n.get('mangledName'), b=r['b'], storage=n.get('storageClass'), inline=n.get('inline'),
                      chain=[(c[0], c[1], c[3]) for c in chain], body=None)
            fnode = fn
        else: fnode = None
        mn = n.get('mangledName')
        if mn and mn in PW.get(a, ()):
            pdecls.append(dict(sym=mn, kind=k, main=bool(r['locok']), body=any(c.get('kind') == 'CompoundStmt' for c in n.get('inner', [])), chain=[(c[0], c[1]) for c in chain]))
        if k in ('CXXRecordDecl',) and n.get('completeDefinition') and n.get('name') in QN.get(a, ()):
            qrecs.append(dict(name=n.get('name'), main=bool(r['locok']), chain=[(c[0], c[1]) for c in chain], tag=n.get('tagUsed')))
        if mn and mn in W and r['locok']:
            decls.append(dict(sym=mn, kind=k, name=n.get('name'), r=r, body=any(c.get('kind') == 'CompoundStmt' for c in n.get('inner', [])),
                              chain=[(c[0], c[1], c[2]) for c in chain], type=(n.get('type') or {}).get('qualType'), implicit=n.get('isImplicit', False)))
            idinfo[n['id']] = mn
        ch = chain
        if k in ('NamespaceDecl', 'CXXRecordDecl', 'ClassTemplateSpecializationDecl'):
            ch = chain + [(k, n.get('name'), r, n.get('tagUsed'))]
        cl = calls
        if k in ('CallExpr', 'CXXMemberCallExpr', 'CXXOperatorCallExpr'):
            cl = calls + [(k, r, n)]
        if k == 'DeclRefExpr':
            rd = (n.get('referencedDecl') or {}).get('id')
            refs.append(dict(kind=k, id=rd, r=r, fn=fn, call=[(c[0], c[1]) for c in cl[-1:]] if cl and cl[-1][2].get('inner') and cl[-1][2]['inner'][0] is not None else []))
        if k == 'MemberExpr':
            rd = n.get('referencedMemberDecl')
            refs.append(dict(kind=k, id=rd, r=r, fn=fn, arrow=n.get('isArrow'), name=n.get('name'), call=[(c[0], c[1]) for c in cl[-1:]] if cl else [], node=n))
        if k in ('CXXRecordDecl', 'ClassTemplateSpecializationDecl') and n.get('completeDefinition') and r['locok'] and not n.get('isImplicit'):
            recs.append(dict(name=n.get('name'), tag=n.get('tagUsed'), r=r, chain=[(c[0], c[1]) for c in chain]))
        for c in n.get('inner', []) or []:
            walk(c, ch, cl, fn)
            if fnode is not None and c.get('kind') == 'CompoundStmt' and fnode['body'] is None: fnode['body'] = (c.get('_r') or {}).get('b')
        # argument ranges of a call: the children after the callee
        if k in ('CallExpr', 'CXXMemberCallExpr'):
            inn = n.get('inner') or []
            cal = inn[0] if inn else {}
            while cal.get('kind') in ('ImplicitCastExpr', 'ParenExpr') and cal.get('inner'): cal = cal['inner'][0]
            ck = cal.get('kind'); cid = (cal.get('referencedDecl') or {}).get('id') if ck == 'DeclRefExpr' else cal.get('referencedMemberDecl') if ck == 'MemberExpr' else None
            if cid is not None:
                calls_all.append(dict(fn=fn, id=cid, r=n.get('_r'), callee=cal.get('_r'), ckind=ck, arrow=cal.get('isArrow'),
                                      base=(cal.get('inner') or [{}])[0].get('_r') if ck == 'MemberExpr' else None,
                                      implicit_this=ck == 'MemberExpr' and bool((cal.get('inner') or [{}])[0].get('implicit') or (cal.get('inner') or [{}])[0].get('isImplicit')),
                                      args=[c.get('_r') for c in inn[1:]], argtypes=[(c.get('type') or {}).get('qualType') for c in inn[1:]]))
    sys.setrecursionlimit(100000)
    walk(j, [], [])
    ids = set(idinfo)
    rr = []
    for x in refs:
        if x['id'] in ids:
            nd = x.pop('node', None)
            if nd is not None and nd.get('inner'): x['base'] = nd['inner'][0].get('_r')
            x['sym'] = idinfo[x['id']]; rr.append(x)
        else: x.pop('node', None)
    cc = [c for c in calls_all if c['id'] in ids]
    for c in cc: c['sym'] = idinfo[c['id']]
    import hashlib
    out.write(json.dumps(dict(row=a, src=src, sha1=hashlib.sha1(open(src, 'rb').read()).hexdigest(), errs=errs, msvc_errs=msvc_errs, decls=decls, refs=rr, calls=cc, pdecls=pdecls, qrecs=qrecs, recs=recs, want=W, inc=re.findall(r'^\s*#\s*include\s*["<]([^">]+)', open(src, encoding='utf-8', errors='replace').read(), re.M))) + '\n'); out.flush()
