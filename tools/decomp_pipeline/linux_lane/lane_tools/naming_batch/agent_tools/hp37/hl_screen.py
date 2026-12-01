#!/usr/bin/env python3
"""hl_screen.py <SLOT_PDB_CLASSES.tsv> <workdir> <out.tsv>: HP30 item 1. For each header_lane / generated_header n pair, decide whether the
engine header already declares the slot member WITH THE PDB SIGNATURE, unconditionally or under an existing opt-in.

Method (clang MS-ABI object, not text): one TU per (header, config) that #defines the config's macros, includes the header and makes a
qualified, non-virtual reference to each pair's member (`p->T::~T()` for a deleting destructor, `p->T::M(args)` otherwise), compiled with
clang --target=i686-pc-windows-msvc -fms-compatibility -Xclang -fno-access-control (access stays in the mangling), then llvm-nm.
  deleting dtor (??_E / ??_G): the class's destructor (declared or implicit) is referenced as `??1<scope>@@<acc>@XZ`; the slot symbol is
    reproduced iff `??_E<scope>@@<acc>PAXI@Z` equals it (virtual, same access, same convention).
  other member: the slot symbol itself must be in the object's symbol table.
Configs: none; each FABLE_* macro the header tests, alone; each macro its include closure tests, alone; each landed includer's FABLE_*
#define set (macros defined before its #include of the header) cut to the closure's macros; the header's own macros together. Every config
is first closed over the header's #error prerequisites (macros an `#error` line names, added until the bare include compiles).
A hit is minimised greedily (drop one macro at a time while the symbol is still reproduced).
Verdict: yes (reproduced with no macro beyond #error prerequisites), opt-in (needs a macro beyond them; listed), no, nocompile. Reads the repo only."""
import sys, csv, os, re, subprocess, collections, json
R = '/home/user/FableDecomp'; INC = R + '/rebuild/include'; S = os.environ['S']
src, wd, out = sys.argv[1:4]; os.makedirs(wd, exist_ok=True)
rows = [r for r in csv.DictReader(open(src), delimiter='\t') if r['kind'] == 'header_lane' and r['generated_header'] == 'n']
if os.environ.get('HL_ONLY'): _only = set(open(os.environ['HL_ONLY']).read().split()); rows = [r for r in rows if r['symbol'] + '@' + r['target'] in _only]
syms = sorted(set(r['symbol'] for r in rows))
u = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True).stdout.split('\n')
DM = {}
for i in range(len(u) - 1):
    if u[i] in syms: DM[u[i]] = u[i + 1]
def split_qual(q):
    depth = 0; cut = -1
    for i in range(len(q) - 1):
        ch = q[i]
        if ch in '<(': depth += 1
        elif ch in '>)': depth -= 1
        elif depth == 0 and q[i:i + 2] == '::': cut = i
    return (q[:cut], q[cut + 2:]) if cut >= 0 else (None, None)
def split_params(p):
    out = []; depth = 0; cur = ''
    for ch in p:
        if ch in '<(': depth += 1
        elif ch in '>)': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return [] if out == ['void'] else out
def parse(sym):
    d = DM.get(sym, '')
    if sym.startswith('??_E') or sym.startswith('??_G'):
        m = re.match(r"^(?:(?:public|protected|private): )?(?:virtual )?void \* __thiscall (.+)::`(?:vector|scalar) deleting dtor'\(unsigned int\)$", d)
        return ('dtor', m.group(1), None, None) if m else None
    m = re.match(r'^(?:(?:public|protected|private): )?(?:(?:virtual|static) )?(.*?)(__thiscall|__cdecl|__fastcall|__stdcall) (.+?)\((.*)\)(.*)$', d)
    if not m: return None
    cls, mem = split_qual(m.group(3))
    if not cls: return None
    return ('mem', cls, mem, (split_params(m.group(4)), 'const' in m.group(5)))
def fwd_decls(cls):
    """namespace-qualified class names inside template arguments -> forward declarations (top-level names need none: the elaborated
    specifier declares them)."""
    out = []
    if '<' not in cls: return out
    for k, q in re.findall(r'\b(class|struct) ((?:\w+::)+\w+)', cls[cls.index('<'):]):
        parts = q.split('::'); out.append(' '.join('namespace %s {' % p for p in parts[:-1]) + ' %s %s; ' % (k, parts[-1]) + '}' * (len(parts) - 1))
    return out
TX = {}
def txt(p):
    if p not in TX:
        try: TX[p] = open(p, encoding='utf-8', errors='replace').read()
        except Exception: TX[p] = ''
    return TX[p]
def guards(t):
    g = set(); L = [l.strip() for l in t.split('\n') if l.strip().startswith('#')]
    for i, l in enumerate(L[:3]):
        m = re.match(r'#\s*ifndef\s+(\w+)', l)
        if m and i + 1 < len(L) and re.match(r'#\s*define\s+' + m.group(1) + r'\b', L[i + 1]): g.add(m.group(1))
    return g
def macros_of(p):
    t = txt(p); g = guards(t); ms = []
    for l in t.split('\n'):
        if re.match(r'\s*#\s*(if|ifdef|ifndef|elif)\b', l):
            for x in re.findall(r'\b(FABLE_\w+)', l):
                if x in g or x in ('FABLE_PORTABLE',) or x in ms: continue
                ms.append(x)
    return ms
def closure(h):
    seen = []; todo = [INC + '/engine/' + h]
    while todo:
        p = todo.pop(0)
        if p in seen or not os.path.exists(p): continue
        seen.append(p)
        for inc in re.findall(r'#\s*include\s+"([^"]+)"', txt(p)):
            for c in (INC + '/' + inc, os.path.join(os.path.dirname(p), inc)):
                if os.path.exists(c): todo.append(os.path.normpath(c)); break
    return seen
inc_cfg = collections.defaultdict(list)
want = set(r['header'] for r in rows)
pat = re.compile(r'#\s*include\s+"engine/([^"]+)"')
for base in (R + '/rebuild/src/compiled', R + '/rebuild/tests'):
    for dp, dn, fn in os.walk(base):
        for f in fn:
            if not f.endswith('.cpp'): continue
            t = txt(os.path.join(dp, f)); TX.pop(os.path.join(dp, f), None)
            if 'engine/' not in t: continue
            defs = []; incs = []
            for l in t.split('\n'):
                m = re.match(r'\s*#\s*define\s+(FABLE_\w+)\b', l)
                if m and m.group(1) not in defs: defs.append(m.group(1))
                m = pat.search(l)
                if m and m.group(1) in want:
                    k = (tuple(sorted(defs)), tuple(incs))
                    if k not in inc_cfg[m.group(1)]: inc_cfg[m.group(1)].append(k)
                m2 = re.match(r'\s*#\s*include\s+("[^"]+"|<[^>]+>)', l)
                if m2 and m2.group(1) not in incs: incs.append(m2.group(1))
CL = ['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-w',
      '-Xclang', '-fno-wchar', '-Xclang', '-fno-access-control', '-ferror-limit=0', '-I' + INC, '-isystem', S + '/wine/vc71/include', '-c']
NC = [0]
def cc(lines, tag):
    cp = os.path.join(wd, tag + '.cpp'); op = os.path.join(wd, tag + '.obj')
    open(cp, 'w').write('\n'.join(lines) + '\n'); NC[0] += 1
    c = subprocess.run(CL + ['-o', op, cp], capture_output=True, text=True, timeout=180)
    if c.returncode != 0: return None, [l for l in c.stderr.splitlines() if ' error: ' in l]
    n = subprocess.run(['llvm-nm', op], capture_output=True, text=True).stdout
    return set(l.split()[-1] for l in n.splitlines() if l.strip()), []
def body(i, p):
    L = fwd_decls(p[1]) + ['typedef %s HL_T%d;' % (p[1], i)]
    if p[0] == 'dtor': L.append('void hl_f%d(HL_T%d* p){ p->HL_T%d::~HL_T%d(); }' % (i, i, i, i))
    else:
        params, const = p[3]; args = []
        for t in params:
            if t.endswith('&'): args.append('hl_mk<%s>()' % t[:-1].strip())
            elif t.endswith('*'): args.append('(%s)0' % t)
            else: args.append('hl_mk<%s>()' % t)
        L.append('void hl_f%d(HL_T%d%s* p){ p->HL_T%d::%s(%s); }' % (i, i, ' const' if const else '', i, p[2], ', '.join(args)))
    return L
PRELUDE = ('"stlport/fable_containers.h"',)
INCS = {}   # (h, macros) -> include prefix in force for this config
def head(h, cfg): return ['#define %s' % m for m in cfg] + ['#include %s' % x for x in INCS.get((h, tuple(cfg)), ())] + ['#include "engine/%s"' % h, 'template<class X> X& hl_mk();']
PRE = {}
def expand(h, cfg, tag):
    """close cfg over #error prerequisites; returns (cfg, prereqs_added, ok, err)"""
    key = (h, tuple(sorted(cfg)))
    if key in PRE: return PRE[key]
    cur = list(cfg); added = []
    for rnd in range(8):
        names, err = cc(head(h, cur), tag + '_b%d' % rnd)
        if names is not None: PRE[key] = (tuple(cur), tuple(added), True, ''); return PRE[key]
        new = []
        for e in err:
            if '#error' in e or 'error: ' in e and 'define ' in e:
                for x in re.findall(r'\b(FABLE_\w+)', e.split('error:', 1)[1]):
                    if x not in cur and x not in new: new.append(x)
        if not new:
            k2 = (h, tuple(cur))
            if INCS.get(k2) is None: INCS[k2] = PRELUDE; continue
            if INCS.get(k2) == PRELUDE: INCS[k2] = (); 
            PRE[key] = (tuple(cur), tuple(added), False, (err[0] if err else '')[:200]); return PRE[key]
        inc0 = INCS.get((h, tuple(cur)))
        cur += new; added += new
        if inc0 is not None: INCS[(h, tuple(cur))] = inc0
    PRE[key] = (tuple(cur), tuple(added), False, 'prereq rounds exhausted'); return PRE[key]
def reproduces(p, sym, names):
    if names is None: return ''
    if p[0] == 'dtor':
        want_ = sym.replace('??_G', '??_E', 1)
        for s in names:
            m = re.match(r'^\?\?1(.+@@)([A-Z]{3})@XZ$', s)
            if m and '??_E' + m.group(1) + m.group(2) + 'PAXI@Z' == want_: return s
        return ''
    return sym if sym in names else ''
def own_dtors(p, sym, names):
    sc = sym[4:].split('@@')[0] + '@@'
    return sorted(s for s in (names or ()) if s.startswith('??1' + sc))
def try_pair(h, cfg, i, p, sym, tag):
    """one pair alone in an expanded cfg -> (hit, dtors_seen, err)"""
    names, err = cc(head(h, cfg) + body(i, p), tag)
    if names is None: return '', [], (err[0] if err else '')[:200]
    return reproduces(p, sym, names), (own_dtors(p, sym, names) if p[0] == 'dtor' else []), ''
by_h = collections.defaultdict(list)
for r in rows: by_h[r['header']].append(r)
res = []; logj = open(os.path.join(wd, 'configs.jsonl'), 'w')
for hi, (h, rs) in enumerate(sorted(by_h.items())):
    prs = [(r, parse(r['symbol'])) for r in rs]
    cl = closure(h); own = macros_of(cl[0]); cm = list(own)
    for p in cl[1:]:
        for m in macros_of(p):
            if m not in cm: cm.append(m)
    cms = set(cm)
    land = []
    for k, incs in inc_cfg.get(h, []):
        if (h, k) not in INCS: INCS[(h, k)] = incs
        if k not in land: land.append(k)
    land = land[:40]
    cfgs = [()] + [(m,) for m in own] + ([tuple(own)] if len(own) > 1 else []) + [(m,) for m in cm if m not in own][:30] + land
    seen = set(); cfgs = [c for c in cfgs if not (c in seen or seen.add(c))]
    st = {i: None for i in range(len(prs))}; info = {i: {'dt': set(), 'err': '', 'vis': 0, 'miss': 0} for i in range(len(prs))}
    ncomp = 0; ntried = 0; berr = []
    for ci, cfg0 in enumerate(cfgs):
        todo = [i for i in range(len(prs)) if prs[i][1] and not st[i]]
        if not todo: break
        cfg, pre, ok, err = expand(h, cfg0, 'h%03d_c%03d' % (hi, ci)); ntried += 1
        logj.write(json.dumps({'header': h, 'cfg0': cfg0, 'cfg': cfg, 'pre': pre, 'ok': ok, 'err': err}) + '\n')
        if not ok: berr.append(err); continue
        ncomp += 1
        lines = head(h, cfg)
        for i in todo: lines += body(i, prs[i][1])
        names, e2 = cc(lines, 'h%03d_c%03d_all' % (hi, ci))
        for i in todo:
            r, p = prs[i]
            if names is not None: hit = reproduces(p, r['symbol'], names); dts = own_dtors(p, r['symbol'], names) if p[0] == 'dtor' else []; e = ''
            else: hit, dts, e = try_pair(h, cfg, i, p, r['symbol'], 'h%03d_c%03d_p%02d' % (hi, ci, i))
            info[i]['dt'].update(dts)
            if names is not None or not e: info[i]['vis'] += 1
            elif re.search(r"no member named|no matching member|too (few|many) arguments|cannot initialize|no viable conversion|non-const", e): info[i]['vis'] += 1; info[i]['miss'] += 1
            if e and not info[i]['err']: info[i]['err'] = '|'.join(cfg) + ': ' + e
            if hit: st[i] = (cfg, pre, hit)
    # minimise opt-in hits
    for i in range(len(prs)):
        if not st[i]: continue
        cfg, pre, hit = st[i]; extra = [m for m in cfg if m not in pre]
        if not extra: continue
        cur = list(cfg); r, p = prs[i]; incs = INCS.get((h, tuple(cfg)), ())
        def setinc(c):
            if (h, tuple(c)) not in INCS: INCS[(h, tuple(c))] = incs
        trial = [x for x in cur if x in cms or x in pre]
        if trial != cur:
            for inc_try in (None, incs):
                k2 = (h, tuple(trial))
                if inc_try is None: INCS.pop(k2, None); PRE.pop((h, tuple(sorted(trial))), None)
                else: INCS[k2] = inc_try; PRE.pop((h, tuple(sorted(trial))), None)
                c2, pre2, ok2, _ = expand(h, tuple(trial), 'h%03d_minc%02d' % (hi, i))
                if ok2 and try_pair(h, c2, i, p, r['symbol'], 'h%03d_minc%02d_p' % (hi, i))[0]: cur = list(c2); incs = INCS.get((h, tuple(c2)), ()); break
        if len([m for m in cur if m not in pre]) > 40: st[i] = (tuple(cur), pre, hit); continue
        for m in [x for x in cur if x not in pre]:
            trial = [x for x in cur if x != m]; setinc(trial)
            c2, pre2, ok2, _ = expand(h, tuple(trial), 'h%03d_min%02d' % (hi, i))
            if not ok2: continue
            r, p = prs[i]; hit2, _, _ = try_pair(h, c2, i, p, r['symbol'], 'h%03d_min%02d_p' % (hi, i))
            if hit2: cur = list(c2)
        base_pre = expand(h, (), 'h%03d_c000' % hi)[1]
        st[i] = (tuple(cur), tuple(sorted(set(pre) | set(base_pre))), hit)
    base = expand(h, (), 'h%03d_c000' % hi)
    for i, (r, p) in enumerate(prs):
        s = st[i]
        if not p: v, ev = 'unparsed', DM.get(r['symbol'], '')
        elif s:
            extra = [m for m in s[0] if m not in base[1] and m not in s[1]]
            inc = INCS.get((h, tuple(s[0])), ())
            inc = (' after #include ' + ' '.join(inc[-3:]) + (' (+%d earlier)' % (len(inc) - 3) if len(inc) > 3 else '')) if inc else ''
            if not extra: v, ev = 'yes', 'macros %s (header #error prerequisites only)%s: object references %s' % ('+'.join(s[0]) or 'none', inc, s[2])
            else: v, ev = 'opt-in', 'with %s (opt-in %s)%s: object references %s' % ('+'.join(s[0]), '+'.join(extra), inc, s[2])
        elif ncomp == 0: v, ev = 'nocompile', 'no config compiled; ' + ('; '.join(sorted(set(berr))[:2]))
        else:
            ev = '%d of %d configs compiled, none reproduces it' % (ncomp, ntried)
            if p[0] == 'dtor': ev += '; own dtor seen: ' + (', '.join(sorted(info[i]['dt'])) or 'none')
            if info[i]['err']: ev += '; first pair error: ' + info[i]['err'][:220]
            ev += '; class visible in %d config(s)' % info[i]['vis']
            v = 'no' if info[i]['vis'] else 'inconclusive'
        res.append([r['symbol'], r['target'], h, v, ev, r['bucket'], r['target_self']])
    print(hi, h, dict(collections.Counter(x[3] for x in res if x[2] == h)), 'compiles', NC[0], flush=True)
with open(out, 'w') as f:
    f.write('pair\ttarget\theader\tdeclared\tevidence\tbucket\ttarget_self\n')
    for x in sorted(res, key=lambda x: (x[3], x[2], x[1])): f.write('\t'.join(x) + '\n')
print(collections.Counter(x[3] for x in res), 'compiles', NC[0])
