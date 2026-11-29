#!/usr/bin/env python3
"""gen481.py <out dir> [rows...]: NF481 caller-respell generator for the made-up-scope / data T1 lines (ENTRIES kinds B_scope_tail,
B_all, B_data, S_scope ...). Text edits driven by the clang JSON locator (tools/ast481.py -> work/ast_all.jsonl); VC7.1 objgate decides.
It never touches the row's own model or self; each row gets all its feasible rebinds in one pass.
Shapes (s = the row's wrong spelling, a bodiless declaration in the row; P = the tracker's proven PDB spelling of the target):
  FREE    P a free function (any namespace): the stand-in prototype becomes P's prototype wrapped in P's namespaces; each call's
          callee becomes the qualified P name.
  STATIC  P a static member of class Q: the stand-in prototype is replaced by a bodiless `class Q { <access>: static ...; };` (r3) in
          Q's namespaces (or the member is added to the row's own bodiless model of Q); callee -> `Q::M`.
  MEMBER  P a non-static member of Q and s a member of a stand-in class S (or a free __fastcall with exactly one parameter = the
          object, which is thiscall-identical): a bodiless `class Q { <access>: [virtual] RET M(PARAMS) [const]; };` (r3) is inserted and
          each call becomes `reinterpret_cast<Q*>(B)->M(...)` (`Q::M` when P is virtual: the stand-in call was direct).
  DATA    P a data symbol: the stand-in extern becomes `extern <PDB type> <name>;` in P's namespaces / a bodiless class with the static
          member; uses are rewritten as `(*reinterpret_cast<OLD*>(&P))` unless the two types are equal (then `P`).
  Non-public P (q1): the bodiless class gets `friend` lines naming the calling class (`friend class ::X;`) or the calling free function
  (its head), as NF443.
Adaptation: T* -> T& arguments get `*(arg)`, T& -> T* get `&(arg)`, integer <-> enum / integer of equal width get a C cast, a pointer
or reference to a different class gets reinterpret_cast; a T* result where P returns T& is wrapped `(&call)` (const_cast when the
stand-in result was non-const); a different class pointer result is reinterpret_cast back. Types P names that the row does not
declare get a forward declaration (class key from ghidra_out/pdb_class_keys.tsv); an enum gets its shared engine/<E>.h header
when one exists (NF300 Q1), otherwise the line is residue.
Writes <out>/rows/<a>.cpp, <out>/PLAN.tsv (row, mode, s, P, target, notes) and <out>/RESIDUE.tsv (target, s, row, reason)."""
import sys, os, re, json, csv, subprocess, collections
R = '/home/user/FableDecomp'; A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODES = set(os.environ['GEN481_MODES'].split(',')) if os.environ.get('GEN481_MODES') else None   # route filter (data_route481 / scope_route481)
out = sys.argv[1]; only = set(sys.argv[2:]); os.makedirs(out + '/rows', exist_ok=True)
CL = list(csv.reader(open(A + '/work/classified.tsv'), delimiter='\t'))[1:]
line_of = {(l[0], l[6]): l for l in CL}
keys = {}
SELFREC = {}   # NF281 D1 (a friend naming a stand-in is held): a free-function friend must be the row's own PDB-agreed self name
try: SELFREC = json.load(open(os.environ.get('TRK_REC', os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/work/trk_base_rec.json')))
except OSError: pass
CLASSES = set()   # every PDB type name (pdb_class_keys.tsv column 1, qualified): an outer scope found here is a class, not a namespace
for l in list(csv.reader(open(R + '/ghidra_out/pdb_class_keys.tsv'), delimiter='\t'))[1:]:
    if len(l) > 2: keys[l[0]] = 'struct' if l[2] == 'U' else 'class'
    if l: CLASSES.add(l[0])
ENGINE = set(os.listdir(R + '/rebuild/include/engine'))
def undname(xs):
    o = subprocess.run(['llvm-undname'], input='\n'.join(xs) + '\n', capture_output=True, text=True).stdout; d = {}
    for b in o.strip().split('\n\n'):
        x = b.split('\n')
        if len(x) >= 2: d[x[0]] = x[1]
    return d
def split_top(s):
    o, dep, cur = [], 0, ''
    for ch in s:
        if ch in '<(': dep += 1
        elif ch in '>)': dep -= 1
        if ch == ',' and dep == 0: o.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): o.append(cur.strip())
    return o
def parse_fn(d):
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
    parts = re.split(r'::(?![^<]*>)', rest[:cut])
    return dict(fn=True, access=acc, storage=sto, ret=ret.strip(), cc=cc, scope=parts[:-1], name=parts[-1],
                params=[] if mt.group(1) == 'void' else split_top(mt.group(1)), const=bool(mt.group(2)))
def parse_data(d):
    m = re.match(r'^(?:(public|protected|private): )?(?:(static) )?(.*?)\s*\b((?:\w+::)*\w+)$', d)
    if not m: return None
    acc, sto, ty, qn = m.groups(); parts = qn.split('::')
    return dict(fn=False, access=acc, storage=sto, type=ty.strip(), scope=parts[:-1], name=parts[-1])
def cty(t):
    """demangled type -> C++ spelling VC7.1 accepts (no class/struct/enum keywords, `> >`)"""
    t = re.sub(r'\b(class|struct|union|enum) ', '', t).strip()
    t = t.replace('>>', '> >').replace('>>', '> >')
    return t
def norm(t): return re.sub(r'\s+', '', cty(t)).replace('const', 'const ')
def base_of(t):
    t = cty(t); return re.sub(r'\bconst\b|[*&\s]', '', t)
INT = {'long', 'unsignedlong', 'int', 'unsignedint', 'bool', 'char', 'unsignedchar', 'short', 'unsignedshort', 'signedchar', 'float', 'double', 'void'}
def classnames(t):
    """the class / enum names a demangled type mentions: (kind, qualified name)"""
    o = []
    for k, n in re.findall(r'\b(class|struct|union|enum) ((?:\w+::)*\w+)(?![\w:<])', t): o.append((k, n))
    return o
SYMS = sorted({x for l in CL for x in (l[6], l[7])})
D = undname(SYMS)
plan, res = [], []
def residue(t, s, a, why): res.append((t, s, a, why))
# NF489: R481-7 base-destructor lines (NF489 dtorid485 BASE_DTOR_CALL; R485 "names stand"): the identity guard is lifted for these
# (caller, target) pairs only, and a nested PDB class (CTCCreatureModeManager::CModeBase) gets an outer bodiless class (R487 pilot).
R4817_BASE = set()
for _f in (os.environ.get('R4817') or '').split(','):
    if _f and os.path.exists(_f):
        for _l in open(_f):
            _x = _l.split()
            if len(_x) >= 2: R4817_BASE.add((_x[0], _x[1]))
STD = set(); M2F = set()
ADDR_ROWS = set((os.environ.get('ADDR_ROWS') or '').split(','))   # NF489: R485-2 pilot rows only   # NF489 shapes, logged in PLAN notes
AST = {}
ASTF = os.environ.get('AST481', A + '/work/ast_all2.jsonl')
for l in open(ASTF):
    j = json.loads(l); AST[j['row']] = j
def nswrap(nss, body):
    for n in reversed(nss): body = 'namespace %s { %s }' % (n, body)
    return body
for a in sorted(AST):
    if only and a not in only: continue
    j = AST[a]; want = j.get('want', {})
    if j.get('errs'):
        for s, t in want.items(): residue(t, s, a, 'row: clang errors at HEAD (%s)' % j['errs'][0][-80:])
        continue
    raw_ = open(j['src'], 'rb').read(); text = raw_.decode('utf-8', 'replace')
    import hashlib
    if j.get('sha1') and hashlib.sha1(raw_).hexdigest() != j['sha1'] or (not j.get('sha1') and os.path.getmtime(j['src']) > os.path.getmtime(ASTF)):
        for s, t in want.items(): residue(t, s, a, 'row: source changed since the locator ran (rerun ast481.py)')
        continue
    edits = []; inserts = collections.OrderedDict(); fwd = set(); incs = set(); done = []; kill = []
    first_use = None
    for s, t in sorted(want.items()):
        L = line_of[(a, s)]; P = L[7]
        ds, dp = D.get(s), D.get(P)
        if not dp or (not ds and not s.startswith(('_', '@'))): residue(t, s, a, 'not demangled'); continue
        if any(x.startswith('??$') and not re.match(r'\?\?\$\?', x) for x in (s, P)):
            residue(t, s, a, 'template function instance (function / member template: shared-header route)'); continue
        DTOR = P.startswith('??1') and '$' not in P and not s.startswith('??')   # NF481 round 2: a free / cfast / member stand-in for a destructor
        if DTOR:
            mq = re.match(r'^[?@_]*(C[A-Z]\w*?)_(?:Destruct|dtor|Dtor|scalar_dtor|Destructor)\b', s); qn = re.match(r'\?\?1(\w+)@', P)
            if mq and qn and mq.group(1) != qn.group(1) and (a, t) not in R4817_BASE:
                residue(t, s, a, 'destructor identity: the stand-in names %s, the PDB destructor is ~%s (base class or mislabel: identity research)' % (mq.group(1), qn.group(1))); continue
        if (s.startswith('??') or P.startswith('??')) and not DTOR:
            kind = 'vftable' if '??_7' in s + P else 'special member / operator'
            residue(t, s, a, kind + ': needs a model / header port'); continue
        if '$' in P or '<' in dp.split('(')[0]: residue(t, s, a, 'template scope or template argument (shared-header route)'); continue
        if ds and '<' in re.sub(r'\b(public|protected|private): ', '', ds).split('(')[0].rsplit('::', 1)[0]: residue(t, s, a, 'stand-in is a member of a class template instance (template scope: shared-header route)'); continue
        decl = [d for d in j['decls'] if d['sym'] == s]
        if not decl: residue(t, s, a, 'stand-in declaration not in the row file (header / implicit / not located)'); continue
        if len(decl) > 1 or decl[0]['body']: residue(t, s, a, 'stand-in has a body or several declarations in the row (inline model)'); continue
        d0 = decl[0]
        pp = parse_fn(dp) if '(' in dp else parse_data(dp)
        ps = (parse_fn(ds) if '(' in ds else parse_data(ds)) if ds else None
        if s.startswith('_') or s.startswith('@'):
            # C names: extern "C" data `_x` or __fastcall `@x@N`
            if s.startswith('@') and d0['kind'] == 'FunctionDecl':
                ps = None
                ty = re.sub(r'\s*__attribute__\(\(fastcall\)\)\s*$', '', d0.get('type') or '')   # NF489: the greedy (.*) below ate the attribute into the last parameter
                m = re.match(r'^(.*?)\s*\((.*)\)(?: __attribute__\(\(fastcall\)\))?$', ty)
                if m: ps = dict(fn=True, access=None, storage=None, ret=m.group(1), cc='__fastcall', scope=[], name=d0['name'], params=split_top(m.group(2)) if m.group(2) not in ('', 'void') else [], const=False)
            elif d0['kind'] == 'VarDecl':
                ps = dict(fn=False, access=None, storage=None, type=d0.get('type') or '', scope=[], name=d0['name'])
        if not pp or not ps: residue(t, s, a, 'spelling not parsed'); continue
        if any(x.startswith('`') or x.startswith('?') for x in pp['scope']): residue(t, s, a, 'anonymous / local scope'); continue
        if pp['scope'] and pp['scope'][0] == 'std': residue(t, s, a, 'std scope (STLport header route)'); continue
        # where does P's scope live: Q = class (last scope token when it is a class), nss = namespaces
        sc = pp['scope']
        isclass = pp.get('storage') in ('static', 'virtual') or pp.get('access') or (pp['fn'] and pp['cc'] == '__thiscall')
        Q = sc[-1] if (sc and isclass) else None
        nss = sc[:-1] if Q else sc
        if Q and any(re.search(r'\b(class|struct)\s+%s\b' % re.escape(n), text) for n in nss): residue(t, s, a, 'nested class scope'); continue
        NEST = DTOR and (a, t) in R4817_BASE and len(nss) == 1 and nss[0] in CLASSES and Q
        if NEST and re.search(r'\b(class|struct)\s+%s\b' % re.escape(nss[0]), text): residue(t, s, a, 'R481-7 nested destructor: outer class %s declared in the row text' % nss[0]); continue
        if not NEST and any('::'.join(nss[:i + 1]) in CLASSES for i in range(len(nss))): residue(t, s, a, 'nested class scope (an outer scope is a PDB class, not a namespace)'); continue
        if any(not re.match(r'^[A-Za-z_]\w*$', n) for n in sc): residue(t, s, a, 'scope path not plain identifiers'); continue
        # is Q already a class the row defines / sees?
        # E1 / E2 (NF481 round 2): P already declared (a header the row includes, or the row's own model) -> no declaration; Q modelled in
        # the row without P -> add P to that model (model edit, as NF438); Q defined in a header without P -> header opt-in route
        pdh = [x for x in j.get('pdecls', []) if x['sym'] == P]
        if any(x['main'] and x['body'] for x in pdh): residue(t, s, a, 'the row defines the PDB symbol itself (strong copy)'); continue
        recs = [r for r in j.get('recs', []) if r['name'] == Q] if Q else []
        qany = [r for r in j.get('qrecs', []) if r['name'] == Q and not r['main']] if Q else []
        declmode = 'BODILESS'
        if pdh: declmode = 'VISIBLE'
        elif Q and recs:
            if len(recs) != 1 or [c[1] for c in recs[0]['chain'] if c[0] == 'NamespaceDecl'] != list(nss) or any(c[0] != 'NamespaceDecl' for c in recs[0]['chain']):
                residue(t, s, a, 'class %s modelled in the row in another scope / more than once' % Q); continue
            if pp.get('storage') == 'virtual': residue(t, s, a, 'virtual PDB member on the row\'s own model of %s (layout)' % Q); continue
            if DTOR: residue(t, s, a, 'destructor of a class the row models (adding a destructor to the model changes it: port)'); continue
            declmode = 'MODEL'
        elif Q and qany: residue(t, s, a, 'class %s comes from an included header that lacks the PDB member (header opt-in route)' % Q); continue
        elif Q and re.search(r'\b(class|struct)\s+%s\b' % re.escape(Q), text):
            # round 2: a top-level forward declaration with the PDB class-key is no obstacle to the bodiless definition after it
            allm = re.findall(r'\b(?:class|struct)\s+%s\b' % re.escape(Q), text)
            fwdm = re.findall(r'(?m)^(class|struct) %s;' % re.escape(Q), text)
            if nss or len(fwdm) != len(allm) or any(k != keys.get(Q, 'class') for k in fwdm):
                residue(t, s, a, 'class %s is declared in the row text (forward / other scope)' % Q); continue
        calls = [c for c in j['calls'] if c['sym'] == s]
        refs = [r for r in j['refs'] if r['sym'] == s]
        mode = 'DATA' if not pp['fn'] else ('FREE' if not Q else 'STATIC' if pp['storage'] == 'static' else 'MEMBER')
        if MODES and mode not in MODES: residue(t, s, a, 'route filter: mode %s not selected' % mode); continue
        if mode == 'DATA' and ps['fn']: residue(t, s, a, 'function stand-in for a data symbol'); continue
        if mode != 'DATA' and not ps['fn']: residue(t, s, a, 'data stand-in for a function'); continue
        addr = False
        if mode == 'STATIC' and refs and not calls and a in ADDR_ROWS and not ps['params'] and not pp['params'] and not ps_member \
           and ps['ret'].rstrip().endswith('*') and pp['ret'].rstrip().endswith('*'):
            addr = True   # NF489 ADDR (R485-2 pilot): an allocator whose address is stored -> `reinterpret_cast<row pointer type>(&Q::M)`
        if mode != 'DATA' and not addr and len(refs) != len(calls): residue(t, s, a, 'non-call reference (address taken / member pointer)'); continue
        if not refs: residue(t, s, a, 'no reference located'); continue
        if any(not r['r'].get('ok') for r in refs) or any(not (c['callee'] or {}).get('ok') for c in calls): residue(t, s, a, 'reference inside a macro expansion'); continue
        # ABI shape
        ps_member = ps['fn'] and ps['cc'] == '__thiscall'
        objarg = False
        if mode == 'MEMBER' and not ps_member:
            if ps['cc'] == '__fastcall' and len(ps['params']) == 1 + len(pp['params']) == 1 and ps['params'][0].rstrip().endswith(('*', '&')): objarg = True
            else:
                if os.environ.get('GENDBG'): print('DBG', a, s, ps, pp, file=sys.stderr)
                if ps['cc'] in ('__stdcall', '__cdecl') or not ps['params']:
                    residue(t, s, a, 'free %s stand-in with %d parameters for a thiscall member: no object expression at the call site (R481-3 research line)' % (ps['cc'], len(ps['params']))); continue
                residue(t, s, a, 'free stand-in for a member with arguments (calling convention differs)'); continue
        m2f = None
        if mode in ('FREE', 'STATIC') and ps_member:
            # NF489 M2F: a thiscall stand-in member with no parameters -> P __fastcall taking the object as its one pointer / reference
            # parameter (ecx = this either way); or a parameterless static P when the call's object is `this` (ecx dead either way)
            if not ps['params'] and pp['cc'] == '__fastcall' and len(pp['params']) == 1 and pp['params'][0].rstrip().endswith(('*', '&')): m2f = 'obj'
            elif not ps['params'] and pp['cc'] == '__fastcall' and not pp['params'] and mode == 'STATIC': m2f = 'this'
            else: residue(t, s, a, 'member stand-in for a free / static function (not the M2F shape: %d stand-in / %d PDB parameters, %s)' % (len(ps['params']), len(pp['params']), pp['cc'])); continue
        std2f = False
        if mode == 'STATIC' and not ps_member and {ps['cc'], pp['cc']} == {'__stdcall', '__fastcall'} and len(ps['params']) == len(pp['params']) and pp['params']:
            # NF489 STD2FAST: under VC7.1 __fastcall only integral / pointer / reference arguments go in ecx / edx (NF489 abicut485 rule); when
            # every P parameter is a class by value, float or double, nothing goes in a register and both conventions are callee-clean stack frames
            def onstack(x):
                x = x.strip()
                return (re.match(r'^(class|struct|union) ', x) and not x.endswith(('*', '&'))) or x in ('float', 'double')
            if all(onstack(x) for x in pp['params']) and (cty(pp['ret']) in ('void', 'bool', 'long', 'int', 'unsigned long', 'unsigned int') or pp['ret'].rstrip().endswith('*')): std2f = True
            else: residue(t, s, a, 'calling convention differs (%s v %s): a P parameter goes in a register under the VC7.1 __fastcall rule' % (ps['cc'], pp['cc'])); continue
        if mode == 'MEMBER' and not ps_member and ps['cc'] in ('__stdcall', '__cdecl'):
            pass
        if mode != 'DATA' and not objarg and not m2f and not std2f and not addr and pp['cc'] != ps['cc'] and not (pp['cc'] in ('__cdecl', '__fastcall') and ps['cc'] in ('__cdecl', '__fastcall') and not pp['params'] and not ps['params']):
            residue(t, s, a, 'calling convention differs (%s v %s)' % (ps['cc'], pp['cc'])); continue
        if mode not in ('DATA',) and not objarg and not m2f and len(ps['params']) != len(pp['params']): residue(t, s, a, 'parameter count differs (identity research)'); continue
        friends = []
        if pp.get('access') in ('protected', 'private') and declmode in ('VISIBLE',):
            residue(t, s, a, 'PDB member is %s and its declaration is not the row\'s (friend needs a header / model edit)' % pp['access']); continue
        if pp.get('access') in ('protected', 'private'):
            if mode == 'DATA' and any('fn' not in r_ for r_ in j['refs'] if r_['sym'] == s): residue(t, s, a, 'PDB data member is %s (rerun ast481.py: references carry no enclosing function)' % pp['access']); continue
            fz = sorted({json.dumps(c['fn'], sort_keys=True) for c in (j['refs'] if mode == 'DATA' else j['calls']) if c['sym'] == s})
            if any(json.loads(x) is None for x in fz): residue(t, s, a, 'PDB member is %s: a reference outside any function' % pp['access']); continue
            fdem = undname([json.loads(x)['mangled'] for x in fz if json.loads(x).get('mangled')])
            why = None
            for x in fz:
                f_ = json.loads(x); fm = f_.get('mangled'); fd = fdem.get(fm or '', '')
                pf = parse_fn(fd) if fd else None
                if not pf: why = 'calling function not demangled (%s)' % (fm or '-')[:50]; break
                if f_['kind'] == 'FunctionTemplateDecl' or '<' in ''.join(pf['scope']): why = 'caller is a template'; break
                if pf['scope'] and (pf['cc'] == '__thiscall' or pf['access']):
                    X = pf['scope'][-1]; xn = pf['scope'][:-1]
                    if X == Q and xn == list(nss): continue
                    if any(re.search(r'\b(class|struct)\s+%s\b' % re.escape(n), text) for n in xn): why = 'caller class is nested'; break
                    if '::'.join(xn + [X]) not in CLASSES: why = 'friend would name the stand-in class %s (NF281 D1: held)' % '::'.join(xn + [X]); break
                    sr = SELFREC.get(a, {}); xm = '@%s@' % '@'.join([X] + xn[::-1])
                    sx = sr.get('pdb_spelling') or sr.get('self_leaf') or ''
                    if not (sr.get('status') in ('agree_pdb', 'rtti_identified') and (xm in sx or re.match(r'\?\?_?[0-9A-Z]%s@' % re.escape(X), sx))):
                        why = 'friend class %s on an unproven self name (row status %s, self %s): identity first' % ('::'.join(xn + [X]), sr.get('status'), (sr.get('self_leaf') or '-')[:60]); break
                    km = re.search(r'\b(class|struct)\s+%s\b' % re.escape(X), text); key = km.group(1) if km else keys.get(X, 'class')
                    fwd.add(nswrap(xn, '%s %s;' % (key, X))); friends.append('friend %s ::%s;' % (key, '::'.join(xn + [X])))
                elif not pf['scope'] and f_['kind'] == 'FunctionDecl' and f_.get('body') and not f_['chain']:
                    head = text[f_['b']:f_['body']]; head = ' '.join(re.sub(r'//[^\n]*|/\*.*?\*/', ' ', head, flags=re.S).split())
                    if re.search(r'\b(static|inline|__forceinline|FABLE_FORCEINLINE|template|extern|__declspec)\b|=|:', head.replace('::', '')): why = 'free caller head not plain'; break
                    sr = SELFREC.get(a, {})
                    if not (sr.get('status') == 'agree_pdb' and sr.get('self_leaf') == fm):
                        why = 'friend would name the stand-in function %s (NF281 D1: held; the row\'s PDB self name is %s: self-name port)' % (fm, sr.get('pdb_spelling') or 'unknown'); break
                    friends.append('friend %s;' % head)
                else: why = 'caller shape for a friend (%s)' % f_['kind']; break
            if why: residue(t, s, a, 'PDB member is %s: %s' % (pp['access'], why)); continue
        acc = pp.get('access') or 'public'
        # types P mentions: forward declarations / enum headers
        txt_types = (pp.get('ret', '') + ' ' + ' '.join(pp.get('params', []))) if pp['fn'] else pp['type']
        bad = None
        for k, n in classnames(txt_types):
            nm = n.split('::')
            short = nm[-1]
            known = re.search(r'\b(class|struct|union|enum)\s+%s\b' % re.escape(short), text) or re.search(r'\btypedef\b[^;]*\b%s\s*;' % re.escape(short), text)
            if k == 'enum':
                if known: continue
                if short + '.h' in ENGINE: incs.add('engine/%s.h' % short); continue
                bad = 'enum %s unknown to the row (no shared enum header)' % n; break
            if known and (m2f or std2f) and len(nm) == 1:
                # NF489: the new shapes insert P's declaration before the stand-in record, which can precede the row's own definition of a
                # type P names (00753c70 models CThing itself): forward-declare it with the row's own class key (harmless before a definition)
                kd = re.search(r'\b(class|struct)\s+%s\b(?!\s*;)' % re.escape(short), text)
                if kd and kd.group(1) in ('class', 'struct'): fwd.add('%s %s;' % (kd.group(1), short)); continue
            if known: continue
            if any(re.search(r'\b(class|struct)\s+%s\b' % re.escape(x), text) for x in nm[:-1]): bad = 'nested type %s' % n; break
            fwd.add(nswrap(nm[:-1], '%s %s;' % ('struct' if k == 'struct' else 'class', short)))
        if bad: residue(t, s, a, bad); continue
        my = []; ok = True
        qual = '::'.join(sc + [pp['name']])
        if mode == 'DATA':
            tp, to = cty(pp['type']), cty(ps['type'])
            same = norm(pp['type']).replace('const ', '') == norm(ps['type']).replace('const ', '')
            # R481-1 (advisor decision, owner delegated): split by the PDB type. scalar / pointer -> the PDB type, no cast (objgate decides;
            # a pointer used through a stand-in pointee then fails to compile: precheck residue); a class object -> class-port route when
            # an engine header defines the class, else the pun (data form of r3, booked).
            pty = pp['type'].strip(); dkind = 'same' if same else ('pointer' if pty.endswith('*') else 'class' if re.match(r'^(class|struct|union) ', pty) else 'scalar')
            if dkind == 'class':
                cn = re.sub(r'^(class|struct|union) ', '', pty).split('::')
                if (cn[-1] + '.h') in ENGINE or ('_'.join(cn) + '.h') in ENGINE:
                    residue(t, s, a, 'R481-1: class-typed PDB data %s has a shared header (class-port route)' % '::'.join(cn)); continue
            arr = re.match(r'^(.*?)\s*\[\d*\]$', (d0.get('type') or '').strip()) if d0 else None
            if arr and not same:
                # the row declares an array (mangled as a pointer); the PDB symbol is the element itself: refer to its address
                if norm(arr.group(1)).replace('const ', '') != norm(pp['type']).replace('const ', ''):
                    residue(t, s, a, 'row array of %s vs PDB data type %s' % (arr.group(1), pp['type'])); continue
                dkind = 'addr'; aty = arr.group(1).strip()
            for r in refs:
                rep = qual if dkind in ('same', 'scalar', 'pointer') else (('const_cast<%s*>(&%s)' % (aty, qual)) if 'const' in norm(pp['type']) and 'const' not in norm(aty) else '(&%s)' % qual) if dkind == 'addr' else '(*reinterpret_cast<%s*>(&%s))' % (to, qual)
                if same and norm(pp['type']) != norm(ps['type']) and 'const' in norm(pp['type']) and 'const' not in norm(ps['type']):
                    rep = 'const_cast<%s&>(%s)' % (to, qual)
                my.append((r['r']['b'], r['r']['e'], rep))
            mem = 'static %s %s;' % (tp, pp['name'])
            if Q: decl_txt = nswrap(nss, '%s %s { %s%s: %s };' % (keys.get(Q, 'class'), Q, ' '.join(friends) + (' ' if friends else ''), acc, mem))
            else: decl_txt = nswrap(nss, 'extern %s %s;' % (tp, pp['name']))
        else:
            ret = cty(pp['ret']); prm = ', '.join(cty(x) for x in pp['params']) or 'void'
            if Q:
                body = '%s%s%s %s(%s)%s;' % ('static ' if mode == 'STATIC' else '', 'virtual ' if pp['storage'] == 'virtual' else '', ret,
                                            (pp['cc'] + ' ') if pp['cc'] != '__thiscall' else '', prm, ' const' if pp['const'] else '')
                body = body.replace(ret + ' ' + (pp['cc'] + ' ' if pp['cc'] != '__thiscall' else '') + '(', ret + ' ' + (pp['cc'] + ' ' if pp['cc'] != '__thiscall' else '') + pp['name'] + '(')
                if DTOR: body = '%s%s();' % ('virtual ' if pp['storage'] == 'virtual' else '', pp['name'])
                mem = body
                decl_txt = nswrap(nss, '%s %s { %s%s: %s };' % (keys.get(Q, 'class'), Q, ' '.join(friends) + (' ' if friends else ''), acc, body))
                if NEST: decl_txt = '%s %s { public: %s %s { %s%s: %s }; };' % (keys.get(nss[0], 'class'), nss[0], keys.get('::'.join(sc), keys.get(Q, 'class')), Q, ' '.join(friends) + (' ' if friends else ''), acc, body)
            else:
                decl_txt = nswrap(nss, '%s %s %s(%s);' % (ret, pp['cc'], pp['name'], prm))
            for c in calls:
                cb, ce = c['callee']['b'], c['callee']['e']
                ctext = text[cb:ce]
                if m2f:
                    if c['ckind'] != 'MemberExpr': ok = 'M2F: member call through %s' % c['ckind']; break
                    if c['implicit_this']: obj = 'this'
                    else:
                        bb = c['base']
                        if not bb or not bb.get('ok'): ok = 'M2F: member call base not located'; break
                        btxt = text[bb['b']:bb['e']].strip(); rest = text[bb['e']:ce]
                        mm = re.match(r'^\s*(->|\.)\s*(?:\w+::)*%s$' % re.escape(ps['name']), rest)
                        if not mm: ok = 'M2F: callee text not B->M / B.M (%r)' % rest[:30]; break
                        obj = btxt if mm.group(1) == '->' else '&(%s)' % btxt
                    if c['args']: ok = 'M2F: the call has arguments'; break
                    if m2f == 'this':
                        if obj != 'this': ok = 'M2F: parameterless static P, but the call object is %r (ecx would change)' % obj[:30]; break
                        argtxt = ''
                    else:
                        pt = pp['params'][0].rstrip()
                        if pt.endswith('&'): argtxt = '*reinterpret_cast<%s*>(%s)' % (cty(pt[:-1]).strip(), obj)
                        else: argtxt = 'reinterpret_cast<%s>(%s)' % (cty(pt), obj)
                    my.append((c['r']['b'], c['r']['e'], '%s(%s)' % (qual, argtxt)))
                    M2F.add((a, s)); new = None
                elif mode in ('FREE', 'STATIC'):
                    new = qual
                    if std2f: STD.add((a, s))
                elif objarg:
                    new = None
                else:
                    qt = ('const ' if pp['const'] else '') + '::'.join(sc)
                    if c['ckind'] != 'MemberExpr': ok = 'member call through %s' % c['ckind']; break
                    qm = re.match(r'^\s*(?:\w+\s*::\s*)+%s\s*$' % re.escape(ps['name']), ctext)
                    if qm and not c['implicit_this']:
                        # a qualified call with implicit this (`S::M(...)` inside a member): direct call, keep it qualified
                        my.append((cb, ce, 'reinterpret_cast<%s*>(this)->%s::%s' % (qt, '::'.join(sc), pp['name'])))
                        new = None
                    elif c['implicit_this']: obj = 'this'
                    else:
                        bb = c['base']
                        if not bb or not bb.get('ok'): ok = 'member call base not located'; break
                        btxt = text[bb['b']:bb['e']]; rest = text[bb['e']:ce]
                        mm = re.match(r'^\s*(->|\.)\s*(?:\w+::)*%s$' % re.escape(ps['name']), rest)
                        if not mm: ok = 'callee text not B->M / B.M (%r)' % rest[:30]; break
                        obj = btxt.strip() if mm.group(1) == '->' else '&(%s)' % btxt.strip()
                        cb = bb['b']
                    if not (qm and not c['implicit_this']):
                        new = 'reinterpret_cast<%s*>(%s)->%s' % (qt, obj, ('::'.join(sc) + '::' if pp['storage'] == 'virtual' or DTOR else '') + pp['name'])
                args = c['args']; atypes = c['argtypes']
                if objarg:
                    # F(p) -> reinterpret_cast<Q*>(p)->M()
                    if len(args) != 1 or not args[0] or not args[0].get('ok'): ok = 'object argument not located'; break
                    atxt = text[args[0]['b']:args[0]['e']]
                    isref = ps['params'][0].rstrip().endswith('&')
                    qt = ('const ' if pp['const'] else '') + '::'.join(sc)
                    obj = '&(%s)' % atxt if isref else atxt
                    my.append((c['r']['b'], c['r']['e'], 'reinterpret_cast<%s*>(%s)->%s()' % (qt, obj, ('::'.join(sc) + '::' if pp['storage'] == 'virtual' or DTOR else '') + pp['name'])))   # NF489: a virtual P is called qualified (direct), as the MEMBER path
                    continue
                if new is not None: my.append((cb, ce, new))
                if m2f:
                    if norm(ps['ret']) != norm(pp['ret']) and not norm(ps['ret']).startswith('void'): ok = 'M2F: return type %s -> %s' % (ps['ret'], pp['ret']); break
                    continue
                for i, (po, pn) in enumerate(zip(ps['params'], pp['params'])):
                    if i >= len(args) or not args[i] or not args[i].get('ok'): ok = 'argument %d not located' % i; break
                    if norm(po) == norm(pn): continue
                    ab, ae = args[i]['b'], args[i]['e']; at = text[ab:ae]
                    bo, bn = base_of(po), base_of(pn)
                    if po.rstrip().endswith('*') and pn.rstrip().endswith('&') and bo == bn: my.append((ab, ae, '*(%s)' % at))
                    elif po.rstrip().endswith('&') and pn.rstrip().endswith('*') and bo == bn: my.append((ab, ae, '&(%s)' % at))
                    elif norm(po).replace('const ', '') == norm(pn).replace('const ', ''): continue
                    elif (pn.startswith('enum ') or bn in INT) and (bo in INT or po.startswith('enum ')) and not po.rstrip().endswith(('*', '&')) and not pn.rstrip().endswith(('*', '&')):
                        my.append((ab, ae, '(%s)(%s)' % (cty(pn), at)))
                    elif pn.rstrip().endswith('*') and po.rstrip().endswith('*'): my.append((ab, ae, 'reinterpret_cast<%s>(%s)' % (cty(pn), at)))
                    elif pn.rstrip().endswith('&') and po.rstrip().endswith('&'): my.append((ab, ae, 'reinterpret_cast<%s>(%s)' % (cty(pn), at)))
                    elif pn.rstrip().endswith('&') and po.rstrip().endswith('*'): my.append((ab, ae, '*reinterpret_cast<%s*>(%s)' % (cty(pn)[:-1].strip(), at)))
                    else: ok = 'parameter %d type %s -> %s' % (i, po, pn); break
                if ok is not True: break
                ro, rn = ps['ret'], pp['ret']
                if norm(ro) != norm(rn) and not norm(ro).startswith('void'):
                    cr = c['r']
                    if ro.rstrip().endswith('*') and rn.rstrip().endswith('&') and base_of(ro) == base_of(rn):
                        wrap = '(&%s)' if ('const' in norm(rn)) == ('const' in norm(ro)) else ('const_cast<%s>(&%%s)' % cty(ro))
                    elif ro.rstrip().endswith('*') and rn.rstrip().endswith('*'): wrap = 'reinterpret_cast<%s>(%%s)' % cty(ro)
                    elif ro.rstrip().endswith('*') and rn.rstrip().endswith('&'): wrap = 'reinterpret_cast<%s>(&%%s)' % cty(ro)
                    elif base_of(ro) in INT and (base_of(rn) in INT or rn.startswith('enum ')): wrap = '((%s)%%s)' % cty(ro)
                    elif norm(ro).replace('const ', '') == norm(rn).replace('const ', ''): wrap = None
                    else: ok = 'return type %s -> %s' % (ro, rn); break
                    if wrap: my.append((cr['b'], cr['b'], 'WRAP:' + wrap, cr['e']))
            if addr and ok is True:
                for r in refs:
                    if not r['r'].get('ok') or r['kind'] != 'DeclRefExpr': ok = 'ADDR: reference not a plain name'; break
                    my.append((r['r']['b'], r['r']['e'], 'reinterpret_cast<%s (%s *)()>(&%s)' % (cty(ps['ret']), ps['cc'], qual)))
            if ok is not True: residue(t, s, a, ok); continue
        # the stand-in declaration: replace it in place when it is a whole top-level / namespace-level statement of its own
        db, de = d0['r']['b'], d0['r']['e']
        tail = text[de:de + 3]
        semi = text.find(';', de)
        if semi < 0 or text[de:semi].strip(): residue(t, s, a, 'stand-in declaration is not a plain statement'); continue
        incls = [c for c in d0['chain'] if c[0] != 'NamespaceDecl']
        if declmode == 'MODEL':
            re_ = recs[0]['r']['e'] - 1
            if text[re_] != '}': residue(t, s, a, 'model end brace not found'); continue
            inserts.setdefault(re_, []).append(' '.join(friends) + (' ' if friends else '') + '%s: %s  /* NF481: PDB member added to the row\'s model */ ' % (acc, mem))
            if not incls and not d0['chain']:
                lb = text.rfind('\n', 0, db) + 1
                kill_decl = (lb, semi + 1, '') if not text[lb:db].strip() else False
            else: kill_decl = False
        elif declmode == 'VISIBLE':
            kill_decl = False
            if not incls and not d0['chain']:
                lb = text.rfind('\n', 0, db) + 1
                if not text[lb:db].strip(): kill_decl = (lb, semi + 1, '')
            inserts.setdefault(db if not kill_decl else kill_decl[0], [])
        elif incls:
            # a member of a stand-in record: leave the record alone, insert P's bodiless declaration before the record's outermost decl
            outer = d0['chain'][0][2]
            inserts.setdefault(outer['b'], []).append(decl_txt)
            kill_decl = False
        else:
            lb = text.rfind('\n', 0, db) + 1
            if text[lb:db].strip() and not re.match(r'^\s*(extern\s+"C"\s*)?$', text[lb:db]): residue(t, s, a, 'stand-in declaration shares its line'); continue
            if d0['chain']:   # inside made-up namespaces: put P's declaration before the outermost namespace
                outer = d0['chain'][0][2]; inserts.setdefault(outer['b'], []).append(decl_txt); kill_decl = False
            else:
                inserts.setdefault(lb, []); kill_decl = (lb, semi + 1, decl_txt + '  /* NF481: PDB declaration (bodiless, r3) */')
        edits.extend(my); done.append((s, P, t, mode + ('+M2F' if m2f else '') + ('+STD2FAST' if std2f else '') + ('+NESTDTOR' if NEST else '') + ('+ADDR' if addr else '')))
        if kill_decl: kill.append(kill_decl)
    if not done: continue
    # apply: unused top-level stand-in declarations are dropped; inserts, replacements and wraps (prefix / suffix inserts) by offset
    note = '// Naming (NF489 gen): ' + '; '.join('0x%s %s (was %s, %s)' % (t.upper(), P, s, m) for s, P, t, m in done) + '\n'
    fw = ''.join(x + '  // NF481: forward declaration\n' for x in sorted(fwd)) + ''.join('#include "%s"\n' % x for x in sorted(incs))
    ops = []   # (pos, order, end, text): applied from the end; order breaks ties at one position (higher first = ends up later)
    for b, e, r in kill: ops.append((b, 1, e, r))
    edits = list(dict.fromkeys(edits))   # one call can be recorded twice (CallExpr + CXXMemberCallExpr)
    for e in edits:
        if len(e) == 4:
            pre, suf = e[2][5:].split('%s'); ops.append((e[3], 3, e[3], suf)); ops.append((e[0], 0, e[0], pre))
        else: ops.append((e[0], 1, e[1], e[2]))
    first = min(inserts)
    if '\n' not in text[:first] and first < len(text) and not text.startswith('//'):
        for s, P, t, m in done: residue(t, s, a, 'row has no header comment block (the declaration would land on line 1)')
        continue
    for b, ds_ in inserts.items():
        ds_ = list(dict.fromkeys(ds_))   # two wrong spellings of one PDB member: declare it once
        txt = ''.join((x if 'NF481: PDB member added' in x else '%s  // NF481: PDB declaration (bodiless, r3)\n' % x) for x in ds_)
        if b == first:
            if text[b - 1:b] == '}' or (ds_ and 'NF481: PDB member added' in ds_[0]):
                # the first edit is inside a model: the note / forward declarations go before the line holding the model's start
                pass
            txt = txt
        ops.append((b, 0, b, txt))
    # the note and forward declarations: before the line of the first top-level insertion / model / killed declaration
    tops = [b for b, ds_ in inserts.items() if not any('NF481: PDB member added' in x for x in ds_)]
    mods = [r['r']['b'] for r in j.get('recs', []) if any(('NF481: PDB member added' in x) for b2, ds2 in inserts.items() for x in ds2 if b2 == r['r']['e'] - 1)]
    anchor = min(tops + mods) if (tops + mods) else first
    anchor = text.rfind('\n', 0, anchor) + 1
    ops.append((anchor, -1, anchor, note + fw))
    rp = sorted([o for o in ops if o[2] > o[0]])
    if any(x[2] > y[0] for x, y in zip(rp, rp[1:])):
        for s, P, t, m in done: residue(t, s, a, 'overlapping edits')
        continue
    newt = text
    for b, o, e, r in sorted(ops, key=lambda x: (x[0], x[1]), reverse=True): newt = newt[:b] + r + newt[e:]
    # one bodiless declaration per class: fold a later `class Q { ... };` (same namespaces) into the first one
    BL = re.compile(r'^(?P<pre>(?:namespace \w+ \{ )*)(?P<k>class|struct) (?P<Q>\w+) \{ (?P<body>.*?) \};(?P<post>(?: \})*)(?P<tail>.*NF481: PDB declaration \(bodiless, r3\).*)$', re.M)
    seen = {}; lines = newt.split('\n')
    for i, ln in enumerate(lines):
        m = BL.match(ln)
        if not m: continue
        key = (m.group('pre'), m.group('Q'))
        if key not in seen: seen[key] = i; continue
        f = BL.match(lines[seen[key]])
        if m.group('body') in f.group('body'):
            lines[i] = '// NF481: %s member declared in the declaration above%s' % (m.group('Q'), m.group('tail').split('*/', 1)[-1] if '*/' in m.group('tail') else ''); continue
        lines[seen[key]] = ln[:0] + f.group('pre') + f.group('k') + ' ' + f.group('Q') + ' { ' + f.group('body') + ' ' + m.group('body') + ' };' + f.group('post') + f.group('tail')
        lines[i] = '// NF481: %s member declared in the declaration above%s' % (m.group('Q'), m.group('tail').split('*/', 1)[-1] if '*/' in m.group('tail') else '')
    newt = '\n'.join(lines)
    open(out + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(newt)
    for s, P, t, m in done: plan.append((a, m, s, P, t, 'fwd=%d inc=%d' % (len(fwd), len(incs))))
with open(out + '/PLAN.tsv', 'w') as f:
    f.write('row\tmode\twrong\tpdb\ttarget\tnote\n' + ''.join('\t'.join(p) + '\n' for p in plan))
with open(out + '/RESIDUE.tsv', 'w') as f:
    f.write('target\twrong_symbol\trow\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
print('plan', len(plan), 'rows', len({p[0] for p in plan}), 'residue', len(res))
print(collections.Counter(p[1] for p in plan))
c = collections.Counter(re.sub(r'\b[0-9a-f]{8}\b|\(.*', '', r[3])[:70] for r in res)
for k, n in c.most_common(40): print(n, k)
