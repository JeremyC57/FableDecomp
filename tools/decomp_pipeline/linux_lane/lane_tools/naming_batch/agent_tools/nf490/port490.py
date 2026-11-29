#!/usr/bin/env python3
# port488.py (NF490): port486.py + BASEDROP=1 (CHAIN_BASE_REDEF generator fix: a B-nobase row's local bodiless callee declaration of
# the direct base is dropped for the base header, route B / R482-1) and NF490 provenance comments.
"""port484.py <batch> <spec.tsv>: NF484 copy of NF483 port483.py plus the R483-1 (B-nobase) checks (marked R483-1 below):
  (i) no dropped HEAD field straddles sizeof(base) (each dropped field's end, measured by a sizeof probe, <= sizeof(base));
  (ii) every dropped field the row's code names outside its declaration binds, in the new TU, a base-subobject field of the SAME name at
       the SAME offset (else USE_MISMATCH: the code would need the header member's name, never an offset cast);
  (iii) the derived class adds no vftable slot (clang MS-ABI vftable of the derived v of `struct Z484 : Base {}`: same entry count) and
       its method sits at the retail slot as `Leaf::M`.
port483 doc:
  generic route-B class-port generator (generalises port_inv482.py from CTCInventoryBase to any
base whose engine header has a landed polymorphic opt-in). spec.tsv columns (tab, '#' comments):
  address  derived_leaf  stub  base_qualified  block_json_key_or_file  extra_deletes(;-sep regex, may be empty)
For each row (HEAD source = the catalog's landed source):
  1. the local stand-in `struct|class <stub> ... };` (balanced braces) is removed; the landed includer's define block (blocks.json key
     `<header>|<guards>`, or a file of lines) is inserted at its place, after a provenance comment; extra_deletes regexes are removed;
  2. the derived local model's base `<stub>` becomes `<base_qualified>` (or `: public <base>` is added when it has none); every qualified
     `<stub>::f(` becomes `<base_qualified>::f(`;
  3. derived fields that lay inside the base (HEAD clang record layout offset < sizeof(base) under the new TU) are dropped; a pad
     `unsigned char _pad_0x<s>[0x<first> - 0x<s>]` fills sizeof(base) .. the first kept field;
  4. clang record layout HEAD v new: every kept field at its HEAD offset and the same sizeof -> batches/<b>/evidence/layout_<a>.txt.
Writes batches/<b>/rows/<a>.cpp, batches/<b>/orig/rows/<a>.cpp (+ orig/tests), work/port_<b>.tsv (address, verdict, detail)."""
import sys, os, re, json, shutil, subprocess, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'; S = str(nf.S)
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled',
      '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
blocks = json.load(open(A + '/work/blocks.json'))
EXTRA = {}   # address -> extra landed opt-in macros (filled by optin483.py: work/extra_<batch>.tsv)
if os.path.exists(A + '/work/extra_%s.tsv' % sys.argv[1]):
    for l in open(A + '/work/extra_%s.tsv' % sys.argv[1]):
        if l.strip(): EXTRA.setdefault(l.split()[0], []).extend(l.split()[1:])
def balanced_end(t, i):
    d = 0
    for j in range(i, len(t)):
        if t[j] == '{': d += 1
        elif t[j] == '}':
            d -= 1
            if d == 0: return j
    return -1
def file_scope_pos(t, pos):
    """NF484: an insertion point at file scope before pos: outside every open brace (namespace X {) and every open #pragma pack(push)"""
    clean = re.sub(r'//[^\n]*|/\*.*?\*/', lambda m: ' ' * len(m.group(0)), t[:pos], flags=re.S)
    stack = []
    for i, ch in enumerate(clean):
        if ch == '{': stack.append(i)
        elif ch == '}' and stack: stack.pop()
    p = stack[0] if stack else pos
    packs = []
    for m in re.finditer(r'^[ \t]*#\s*pragma\s+pack\s*\(\s*(push|pop)', clean[:p], re.M):
        if m.group(1) == 'push': packs.append(m.start())
        elif packs: packs.pop()
    if packs: p = packs[0]
    return t.rfind('\n', 0, p) + 1
def layout(path, cls):
    probe = path[:-4] + '_probe.cpp'   # the probe copy forces the record layout dump (sizeof); the row text itself is not changed
    open(probe, 'w').write(open(path, encoding='utf-8').read() + '\nint z483_sizeof_probe = sizeof(%s);\n' % cls)
    p = subprocess.run(CL + [probe], capture_output=True, text=True, timeout=300)
    errs = [l for l in p.stderr.splitlines() if ' error: ' in l]
    out = {}
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        lines = blk.strip('\n').splitlines()
        if not lines: continue
        m = re.match(r'\s*0 \| (?:class|struct) (\S+)( \(empty\))?$', lines[0])
        if not m or m.group(1) not in (cls, cls.split('::')[-1]): continue
        fields = []; size = None; base_size = {}
        for l in lines[1:]:
            mm = re.match(r'\s*(\d+) \|( +)(.*)$', l)
            if mm:
                depth = (len(mm.group(2)) - 1) // 2; off = int(mm.group(1)); what = mm.group(3)
                if depth == 1 and not re.search(r'\((primary |non-virtual |virtual )?base\)|vftable pointer\)|\(vfptr\)', what):
                    fn = re.search(r'(\w+)(\s*\[\d+\])?$', what)
                    if fn: fields.append((off, fn.group(1), what))
                if depth == 1 and re.search(r'base\)', what): base_size[what] = off
            ms = re.search(r'\[sizeof=(\d+)', l)
            if ms: size = int(ms.group(1))
        out = {'fields': fields, 'size': size}
        break
    return out, errs
def sizeof_base(path, base, qbase=None):
    probe = path[:-4] + '_bprobe.cpp'   # NF484: force the base's layout (a base no code needs is never laid out)
    open(probe, 'w').write(open(path, encoding='utf-8').read() + '\nint z484_base_probe = sizeof(%s);\n' % (qbase or base))
    p = subprocess.run(CL + [probe], capture_output=True, text=True, timeout=300)
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        lines = blk.strip('\n').splitlines()
        if lines and re.match(r'\s*0 \| (?:class|struct) (?:\w+::)*%s$' % re.escape(base), lines[0]):
            for l in lines:
                ms = re.search(r'\[sizeof=(\d+)', l)
                if ms: return int(ms.group(1))
    return None

CLV = [x for x in CL[:-2] if x != '-fsyntax-only'] + ['-Xclang', '-fdump-vtable-layouts', '-S', '-emit-llvm']
def field_ends(hp, leaf, drop):
    """HEAD TU: end offset of each dropped field (offset + sizeof(member)) via one probe struct per field"""
    probe = hp[:-4] + '_szprobe.cpp'; t = open(hp, encoding='utf-8').read() + '\n'
    for i, (off, name, what) in enumerate(drop):
        t += 'struct ZSZ484_%d { char z[sizeof(((%s*)0)->%s)]; }; int zsz484_%d = sizeof(ZSZ484_%d);\n' % (i, leaf, name, i, i)
    open(probe, 'w').write(t)
    p = subprocess.run(CL + [probe], capture_output=True, text=True, timeout=300)
    res = {}
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        m = re.match(r'\s*0 \| struct ZSZ484_(\d+)\s', blk.strip('\n') + '\n')
        ms = re.search(r'\[sizeof=(\d+)', blk)
        if m and ms: res[int(m.group(1))] = int(ms.group(1))
    return [(drop[i][0], drop[i][1], drop[i][0] + res[i] if i in res else None) for i in range(len(drop))]
def base_fields(npth, leaf):
    """new TU: every field inside the derived class's base subobjects (any depth), absolute offset -> name"""
    probe = npth[:-4] + '_probe.cpp'
    open(probe, 'w').write(open(npth, encoding='utf-8').read() + '\nint z483_sizeof_probe = sizeof(%s);\n' % leaf)
    p = subprocess.run(CL + [probe], capture_output=True, text=True, timeout=300)
    out = set()
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        lines = blk.strip('\n').splitlines()
        if not lines: continue
        m = re.match(r'\s*0 \| (?:class|struct) (\S+)$', lines[0])
        if not m or m.group(1) not in (leaf, leaf.split('::')[-1]): continue
        inbase = False
        for l in lines[1:]:
            mm = re.match(r'\s*(\d+) \|( +)(.*)$', l)
            if not mm: continue
            depth = (len(mm.group(2)) - 1) // 2; what = mm.group(3)
            if depth == 1: inbase = bool(re.search(r'\((primary |non-virtual |virtual )?base\)', what)); continue
            if inbase:
                fn = re.search(r'(\w+)(\s*\[\d+\])?$', what)
                if fn and not re.search(r'base\)|vftable pointer\)|\(vfptr\)', what): out.add((int(mm.group(1)), fn.group(1)))
        break
    return out
def vtab(path, leaf, base):
    probe = path[:-4] + '_vtprobe.cpp'
    open(probe, 'w').write(open(path, encoding='utf-8').read() + '\nstruct Z484 : %s { };\nvoid z484a(Z484* p) { delete p; }\nvoid z484b(%s* p) { delete p; }\n' % (base, leaf))
    ll = path[:-4] + '_vt.ll'
    p = subprocess.run(CLV + ['-o', ll, probe], capture_output=True, text=True, timeout=300)
    txt = p.stdout + p.stderr
    defs = set(re.findall(r'^define [^@\n]*@"?([^"(\s]+)"?\(', open(ll).read(), re.M)) if os.path.exists(ll) else set()
    def tab(who):
        m = re.search(r"^VFTable for '[^\n]*?' in '(?:\w+::)*%s' \((\d+) entries\)\.\n((?:\s+\d+ \|[^\n]*\n)+)" % re.escape(who.split('::')[-1]), txt, re.M)
        if not m: m = re.search(r"^VFTable for '(?:\w+::)*%s' \((\d+) entries\)\.\n((?:\s+\d+ \|[^\n]*\n)+)" % re.escape(who.split('::')[-1]), txt, re.M)
        if not m: return None
        sl = {}
        for l in m.group(2).splitlines():
            mm = re.match(r'\s+(\d+) \| (.*)', l)
            if mm: sl[int(mm.group(1)) - 1] = mm.group(2)
        return int(m.group(1)), sl
    return tab(leaf), tab('Z484'), [l for l in txt.splitlines() if ' error: ' in l][:2], defs
import csv as _csv
QUAL = {r['address']: r['class'] for r in _csv.DictReader(open(A + '/input/TRIAGE.tsv'), delimiter='\t')}
POOL = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
def r483_checks(a, leaf, base, hp, npth, s, drop, bsz, spec):
    res = []
    q = QUAL.get(a, leaf)
    ends = field_ends(hp, q, drop)
    hm0 = re.search(r'^[ \t]*(?:class|struct) %s\s*:[^{;]*\{' % re.escape(leaf), s, re.M); be0 = balanced_end(s, hm0.end() - 1)
    outside0 = re.sub(r'//[^\n]*', '', s[:hm0.start()] + s[be0:])
    def padlike(n): return re.match(r'_?(pad|unk|gap|_pad)\w*$', n, re.I) and not re.search(r'\b%s\b' % re.escape(n), outside0)
    sp = [(n, o, e) for o, n, e in ends if e is not None and e > bsz and padlike(n)]
    st = [(n, o, e) for o, n, e in ends if (e is None or e > bsz) and not (e is not None and padlike(n))]
    if sp: res.append('unused-pad-straddle-split%s' % [(n, hex(o), hex(e)) for n, o, e in sp])
    res.append(('FAIL straddle %s' % st) if st else 'no-straddle-except-split-pads(%d dropped, max end of non-pad %s <= 0x%x)' % (len(ends), hex(max([e for _, n, e in ends if not (e and e > bsz)] or [0])), bsz))
    hm = re.search(r'^[ \t]*(?:class|struct) %s\s*:[^{;]*\{' % re.escape(leaf), s, re.M); be = balanced_end(s, hm.end() - 1)
    outside = s[:hm.start()] + s[be:]
    outside = re.sub(r'//[^\n]*', '', outside)
    bf = base_fields(npth, q)
    used = [(o, n) for o, n, _ in drop if re.search(r'\b%s\b' % re.escape(n), outside)]
    bad = [(n, hex(o)) for o, n in used if (o, n) not in bf]
    res.append(('FAIL USE_MISMATCH %s (base fields %s)' % (bad, sorted((hex(o), n) for o, n in bf))) if bad else 'uses-bind-header-member%s' % ([n for _, n in used] or ''))
    lt, zt, verr, defs = vtab(npth, q, base)
    pv = POOL[a][2]
    res.append(('clang-self-def==pdb_virtual' if pv in defs else 'FAIL clang does not define %s (defines %s)' % (pv, sorted(d for d in defs if ('@' + leaf.split('::')[-1] + '@') in d)[:4])))
    if not lt or not zt: res.append('FAIL no vftable dump %s' % verr)
    else:
        rs = [int(x.rsplit(':', 1)[1]) for x in POOL[a][4].split(';') if ':' in x]
        M = re.match(r'\?([^@]+)@', POOL[a][2]).group(1)
        hit = [i for i, e in lt[1].items() if re.search(r'(?<![\w:])%s::%s\(' % (re.escape(leaf.split('::')[-1]), re.escape(M)), e) or re.search(r'::%s::%s\(' % (re.escape(leaf.split('::')[-1]), re.escape(M)), e)]
        if lt[0] != zt[0]: res.append('FAIL vftable entries %d != base %d (new slots)' % (lt[0], zt[0]))
        else: res.append('vftable-entries-equal(%d)' % lt[0])
        if not any(i in rs for i in hit): res.append('FAIL override slot %s not retail %s' % (hit, rs))
        else: res.append('override-at-retail-slot(%s)' % ','.join(map(str, hit)))
    return res

RENAME = os.environ.get('RENAME') == '1'
PLACEHOLDER = os.environ.get('PLACEHOLDER') == '1'
def base_field_map(path, base):
    """new TU: the base record's own fields at any depth (offsets from the base start), offset -> [names]"""
    probe = path[:-4] + '_bmprobe.cpp'
    open(probe, 'w').write(open(path, encoding='utf-8').read() + '\nint z484_bm_probe = sizeof(%s);\n' % base)
    p = subprocess.run(CL + [probe], capture_output=True, text=True, timeout=300)
    out = {}
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        lines = blk.strip('\n').splitlines()
        if not lines or not re.match(r'\s*0 \| (?:class|struct) (?:\w+::)*%s$' % re.escape(base.split('::')[-1]), lines[0]): continue
        for l in lines[1:]:
            mm = re.match(r'\s*(\d+) \|( +)(.*)$', l)
            if not mm or re.search(r'base\)|vftable pointer\)|\(vfptr\)', mm.group(3)): continue
            fn = re.search(r'(\w+)(\s*\[\d+\])?$', mm.group(3))
            if fn and not re.match(r'_?_?pad', fn.group(1)): out.setdefault(int(mm.group(1)), []).append(fn.group(1))
        break
    return out
CHAIN = os.environ.get('CHAIN') == '1'
CLS = [x for x in CL[:-2]]   # syntax only, no dumps
def local_def_span(t, X):
    """span of the row's own definition `class|struct X ... { ... };` (any scope), or None"""
    m = re.search(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(class|struct|union|enum)\s+%s\b[^;{()]*\{' % re.escape(X), t, re.M)
    if not m: return None
    e = balanced_end(t, m.end() - 1)
    if e < 0: return None
    semi = t.find(';', e)
    if semi < 0 or t[e + 1:semi].strip(): return None
    end = semi + 1 + (1 if t[semi + 1:semi + 2] == '\n' else 0)
    return m.start(), end, m.group(1)
def local_layout(path, X):
    lo, er = layout(path, X)
    return lo
def chain_drop(a, s, leaf, base, tmp, pre_txt=None):
    """CHAIN=1 (step 2, header-chain collisions): while clang reports `redefinition of 'X'` (X defined both by the base header's chain and
    by the row), drop the row's local definition of X; returns (s, dropped [(X, key, head_size, new_size, fields_ok)], error)"""
    dropped = []; headp = tmp + '/%s_head.cpp' % a
    for it in range(10):
        pth = tmp + '/%s_chain.cpp' % a; open(pth, 'w').write(s)
        p = subprocess.run(CLS + [pth], capture_output=True, text=True, timeout=300)
        xs = []
        for X in re.findall(r"error: redefinition of '(\w+)'", p.stderr):
            if X not in xs: xs.append(X)
        if not xs: return s, dropped, None
        progressed = False
        for X in xs:
            if BASEDROP and X == base.split('::')[-1] and X != leaf.split('::')[-1]:
                sp = base_decl_span(s, X)
                if sp is None: return s, dropped, 'redefinition of the base class %s: the row\'s local %s is not a bodiless callee declaration' % (X, X)
                mark = '// NF490 (route B, R482-1): the row\'s bodiless callee declaration of the base %s is dropped; the base header declares it\n' % X
                s = s[:sp[0]] + mark + s[sp[1]:]; BASEDROPPED.append(X); progressed = True; continue
            if X in (leaf.split('::')[-1], base.split('::')[-1]): return s, dropped, 'redefinition of the derived / base class %s' % X
            sp = local_def_span(s, X)
            if not sp: return s, dropped, 'redefinition of %s: no local definition found to drop' % X
            mark = '// NF490 (header chain): the row\'s local %s %s is dropped; the base header\'s chain defines it\n' % (sp[2], X)
            s = s[:sp[0]] + mark + s[sp[1]:]
            dropped.append(X); progressed = True
            if pre_txt and pre_txt in s:   # the define / include block moves up to the first dropped definition (uses before the block)
                bi = s.index(pre_txt); di = s.index(mark)
                if di < bi:
                    s = s[:bi] + s[bi + len(pre_txt):]
                    q = file_scope_pos(s, s.index(mark)); s = s[:q] + pre_txt + s[q:]
        if not progressed: break
    return s, dropped, 'chain did not converge'
BASEDROP = os.environ.get('BASEDROP') == '1'   # NF490 generator fix: CHAIN_BASE_REDEF, B-nobase rows with a local callee model of the base
BASEDROPPED = []
STUBRENAME = os.environ.get('STUBRENAME') == '1'   # NF490 step 3: stand-in-member respell pilot
def base_decl_span(t, X):
    """NF490: span of the row's local `class|struct X { ... };` (also after `namespace N {` on the same line) when it is a bodiless callee
    declaration: only access labels and member-function declarations (each statement has a parameter list, no body, no data member,
    no nested type, no base clause); else None"""
    for m in re.finditer(r'(?<![\w:])(class|struct)\s+%s\s*\{' % re.escape(X), t):
        e = balanced_end(t, m.end() - 1)
        if e < 0: continue
        semi = t.find(';', e)
        if semi < 0 or t[e + 1:semi].strip(): continue
        body = re.sub(r'//[^\n]*|/\*.*?\*/', '', t[m.end():e], flags=re.S)
        body = re.sub(r'\b(public|protected|private)\s*:', '', body)
        if '{' in body or '}' in body: return None
        sts = [x.strip() for x in body.split(';') if x.strip()]
        if not sts or not all(re.search(r'\w\s*\(.*\)\s*(const)?\s*(=\s*0)?$', x, re.S) for x in sts): return None
        if any(re.match(r'(typedef|enum|class|struct|union|friend|using)\b', x) for x in sts): return None
        end = semi + 1 + (1 if t[semi + 1:semi + 2] == '\n' else 0)
        return m.start(), end
    return None
def chain_layout_check(a, dropped, npth):
    """each dropped local class: HEAD (row's own) sizeof and named field offsets v the header's definition in the new TU"""
    out = []; ok = True
    hp = A + '/work/port_tmp/%s_head.cpp' % a
    for X in dropped:
        hl, he = layout(hp, X); nl, ne = layout(npth, X)
        hf = {n: o for o, n, _ in hl.get('fields', [])}; nf_ = {n: o for o, n, _ in nl.get('fields', [])}
        same = [n for n in hf if n in nf_ and hf[n] == nf_[n]]; diff = [n for n in hf if n in nf_ and hf[n] != nf_[n]]
        sz = (hl.get('size'), nl.get('size'))
        good = sz[0] == sz[1] and not diff
        ok = ok and good
        out.append('%s sizeof %s->%s same-offset %d moved %s%s' % (X, sz[0], sz[1], len(same), diff, '' if good else ' FAIL'))
    return ok, out

# ---- NF490 (2026-11-29) step 1 fix: the GEN_CRASH rows. blocks.json held keys `<h>|<macros>` mapped to ['', []] (no landed includer
# uses exactly that set), so `[l for l in lines if '#include' in l][-1]` raised IndexError. get_block() now synthesizes the block from the
# key: `#define M` for every macro (each must be a landed opt-in: defined alone on a `#define` line by >= 1 landed source, R483-5 "any
# subset of landed opt-ins") + `#include "engine/<h>"`; the witness list goes to work/synth_blocks.tsv. reparent_check() refuses a spec whose
# base is not the derived class's DIRECT (RTTI primary) base in ghidra_out/rtti_bases.tsv (R484-5: never re-parent).
import glob as _glob
_SRCTXT = None
def _landed_defs(m):
    global _SRCTXT
    if _SRCTXT is None:
        _SRCTXT = {}
        for f in _glob.glob(R + '/rebuild/src/compiled/**/*.cpp', recursive=True):
            try: _SRCTXT[f] = open(f, encoding='utf-8', errors='replace').read()
            except Exception: pass
    rx = re.compile(r'^\s*#define\s+%s\s*$' % re.escape(m), re.M)
    return [os.path.relpath(f, R + '/rebuild/src/compiled') for f, tx in _SRCTXT.items() if rx.search(tx)]
def get_block(bk):
    if bk in blocks and any('#include' in l for l in blocks[bk][1]): return blocks[bk][1]
    if bk not in blocks and os.path.exists(bk): return [l.rstrip('\n') for l in open(bk)]
    h, _, ms = bk.partition('|'); ms = [m for m in ms.split(',') if m]
    assert os.path.exists(R + '/rebuild/include/engine/' + h), 'SYNTH: no header engine/%s' % h
    wit = []
    for m in ms:
        w = _landed_defs(m); assert w, 'SYNTH: %s is not a landed opt-in (no landed `#define`)' % m
        wit.append('%s:%d:%s' % (m, len(w), w[0]))
    lines = ['#define %s' % m for m in ms] + ['#include "engine/%s"' % h]
    blocks[bk] = ['synthesized(NF490): ' + ', '.join(wit), lines]
    open(A + '/work/synth_blocks.tsv', 'a').write('%s\t%s\n' % (bk, '; '.join(wit)))
    return lines
_RB = {}
for _l in open(R + '/ghidra_out/rtti_bases.tsv', encoding='utf-8', errors='replace'):
    _f = _l.rstrip('\n').split('\t')
    if len(_f) >= 4 and _f[0] != 'typedesc': _RB.setdefault(_f[1], _f[3])
def reparent_check(a, leaf, base):
    q = QUAL.get(a, leaf); d = _RB.get(q) or _RB.get(leaf)
    if d is None: return
    prim = d.split(';')[0].split('@')[0]
    assert prim.split('::')[-1] == base.split('::')[-1], 'REPARENT: direct (RTTI primary) base of %s is %s, spec base %s (R484-5)' % (q, prim, base)
b, spec = sys.argv[1:3]; B = A + '/batches/' + b
for d in ('rows', 'orig/rows', 'orig/tests', 'evidence'): os.makedirs(os.path.join(B, d), exist_ok=True)
rep = open(A + '/work/port_%s.tsv' % b, 'a')
for r in csv.reader(open(spec), delimiter='\t'):
    if not r or r[0].startswith('#'): continue
    a, leaf, stub, base, bk = r[:5]; extra = [x for x in (r[5].split(';') if len(r) > 5 else []) if x]
    try:
        PRE_TXT = None
        src = open(nf.src_of(a), encoding='utf-8').read(); s = src
        lines = get_block(bk)   # NF490: an empty / missing blocks.json key is synthesized from its landed opt-ins (was IndexError)
        reparent_check(a, leaf, base)
        pre = ('// NF490 class port (2026-11-29, route B / R482-1): the base is the shared %s (its engine header under the landed define\n'
               '// block below, copied from the landed includer %s), replacing this row\'s stand-in `%s`; %s stays the row\'s local\n'
               '// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).\n') % (
               base, blocks[bk][0] if bk in blocks else os.path.basename(bk), stub, leaf)
        if stub == '-':   # R483-1 (route B-nobase): no stand-in base to swap
            pre = ('// NF490 class port (2026-11-29, route B-nobase / R483-1, R484-5): the base is the shared %s (its engine header under the landed\n'
                   '// define block below, copied from the landed includer %s). %s stays the row\'s local retail-offset model, now derived\n'
                   '// from it; the fields it modelled for the base\'s bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the\n'
                   '// Ego_r / FableWin U spelling of the self).\n') % (base, blocks[bk][0] if bk in blocks else os.path.basename(bk), leaf)
        hdr_inc = [l for l in lines if '#include' in l][-1]
        incm = re.search(r'^[ \t]*' + re.escape(hdr_inc.strip()) + r'[^\n]*\n', s, re.M)
        if incm:   # the row already includes the base header without the opt-in: the define lines go just before that include
            dl = [l for l in lines if re.match(r'\s*#\s*define', l) and not re.search(r'^[ \t]*' + re.escape(l.strip()) + r'\b', s[:incm.start()], re.M)]
            dl += ['#define %s   // NF490: landed opt-in (declares a member this row uses)' % x for x in EXTRA.get(a, [])]
            s = s[:incm.start()] + pre.replace('block below', 'block: the opt-in defines below') + '\n'.join(dl) + '\n' + s[incm.start():]
            pre = None
        else:
            pre += '\n'.join(lines + ['#define %s   // NF490: landed opt-in (declares a member this row uses)' % x for x in EXTRA.get(a, [])][:0]) + '\n'
            if EXTRA.get(a):
                hi = pre.rfind('#include'); pre = pre[:hi] + ''.join('#define %s   // NF490: landed opt-in (declares a member this row uses)\n' % x for x in EXTRA[a]) + pre[hi:]
        m = None if pre is None else re.search(r'^[ \t]*(struct|class) %s\b[^;{]*\{' % re.escape(stub), s, re.M) if stub != '-' else None
        if m:
            e = balanced_end(s, m.end() - 1); semi = s.index(';', e)
            end = semi + 1 + (1 if s[semi + 1:semi + 2] == '\n' else 0)
            s = s[:m.start()] + s[end:]; q = file_scope_pos(s, m.start()); s = s[:q] + pre + s[q:]; PRE_TXT = pre   # NF484: at file scope (a stub inside a namespace)
        elif pre is not None:
            hm0 = re.search(r'^[ \t]*(class|struct) %s\b[^;]*?\{' % re.escape(leaf), s, re.M | re.S)
            s = s[:file_scope_pos(s, hm0.start())] + pre + '\n' + s[file_scope_pos(s, hm0.start()):]; PRE_TXT = pre
        for x in extra:
            s2 = re.sub(x, '', s, count=1, flags=re.M | re.S); assert s2 != s, ('extra not found', x); s = s2
        hm = re.search(r'^([ \t]*(?:class|struct) %s)\s*(:[^{;]*)?\{' % re.escape(leaf), s, re.M)
        assert hm, 'derived model not found'
        bl = hm.group(2)
        if stub != '-' and bl and re.search(r'\b%s\b' % re.escape(stub), bl):
            nbl = re.sub(r'\b%s\b' % re.escape(stub), base, bl, count=1)
        elif not bl: nbl = ' : public %s ' % base
        else: raise AssertionError('derived base list `%s` does not name the stub' % bl.strip())
        if not nbl.rstrip().endswith(' '): nbl = nbl.rstrip() + ' '
        s = s[:hm.start(2) if bl else hm.end(1)] + (nbl if bl else nbl) + s[hm.end(2) if bl else hm.end(1):]
        if stub != '-' and stub != base:
            s = re.sub(r'(?<![\w:])%s::(~?\w+)' % re.escape(stub), base + r'::\1', s)
        # field pass: HEAD layout of the derived class, sizeof(base) under the new TU
        tmp = A + '/work/port_tmp'; os.makedirs(tmp, exist_ok=True)
        chained = []; del BASEDROPPED[:]
        if CHAIN:
            shutil.copy(nf.src_of(a), tmp + '/%s_head.cpp' % a)
            s, chained, cerr = chain_drop(a, s, leaf, base, tmp, PRE_TXT)
            if cerr: raise AssertionError('CHAIN: ' + cerr + ' (dropped so far %s)' % chained)
        hp = tmp + '/%s_head.cpp' % a; npth = tmp + '/%s_new.cpp' % a
        shutil.copy(nf.src_of(a), hp); open(npth, 'w').write(s)
        hl, herr = layout(hp, QUAL.get(a, leaf)); bsz = sizeof_base(npth, base.split('::')[-1], base)
        if not hl.get('fields') and hl.get('size') is None: raise AssertionError('no HEAD layout of %s (clang: %s)' % (leaf, herr[:1]))
        assert bsz, 'no sizeof(base) from the new TU (clang errors?)'
        drop = [f for f in hl.get('fields', []) if f[0] < bsz]
        keep = [f for f in hl.get('fields', []) if f[0] >= bsz]
        hm = re.search(r'^[ \t]*(?:class|struct) %s\s*:[^{;]*\{' % re.escape(leaf), s, re.M); bstart = hm.end(); bend = balanced_end(s, hm.end() - 1)
        body = s[bstart:bend]
        placeholders = []
        if PLACEHOLDER:   # R484-4 variant: the row's stand-in `virtual ... vNN(...);` slots (its own model of the base's vfptr), unused anywhere else
            for pm in list(re.finditer(r'^[ \t]*virtual\s+[^;\n(){}]*?\b(v_?\d+\w*)\s*\([^;{}]*\)\s*(const)?\s*;[^\n]*\n', body, re.M)):
                nm = pm.group(1); rest = re.sub(r'//[^\n]*', '', s[:bstart] + body.replace(pm.group(0), '') + s[bend:])
                if re.search(r'\b%s\b' % re.escape(nm), rest): raise AssertionError('PLACEHOLDER: %s is used by the row code' % nm)
                placeholders.append(nm)
            for nm in placeholders:
                body = re.sub(r'^[ \t]*virtual\s+[^;\n(){}]*?\b%s\s*\([^;{}]*\)\s*(const)?\s*;[^\n]*\n' % re.escape(nm), '', body, count=1, flags=re.M)
        for off, name, what in drop:
            body2 = re.sub(r'^[ \t]*[^;\n(){}]*?\b%s\b(\s*\[[^\]]*\])?\s*;[^\n]*\n' % re.escape(name), '', body, count=1, flags=re.M)
            assert body2 != body, 'cannot drop field %s' % name; body = body2
        open(npth, 'w').write(s[:bstart] + body + s[bend:])
        renamed = []; stubren = []
        if RENAME:   # R483-1: code that named a dropped field now names the base header's member at that offset (never an offset cast)
            bmap = base_field_map(npth, base)
            t2 = s[:bstart] + body + s[bend:]
            for off, name, what in drop:
                if (off, name) in {(o, n) for o, ns_ in bmap.items() for n in ns_ for o in [o]}: continue
                if not re.search(r'\b%s\b' % re.escape(name), re.sub(r'//[^\n]*', '', t2)): continue
                c = bmap.get(off, [])
                if len(c) != 1: raise AssertionError('RENAME: dropped field %s@0x%x is used and the base has %s at that offset' % (name, off, c or 'no field'))
                if re.search(r'[\w\]>*&]\s+\**%s\s*(\[[^\]]*\])?\s*[;=]' % re.escape(name), re.sub(r'//[^\n]*', '', t2)):
                    raise AssertionError('RENAME: %s is still declared elsewhere in the row' % name)
                t2 = re.sub(r'(?<![\w.:>])%s\b|(?<=->)%s\b|(?<=\.)%s\b' % ((re.escape(name),) * 3), c[0], t2); renamed.append('%s->%s@0x%x' % (name, c[0], off))
            s = t2; bstart = s.find('{', s.find('class ' + leaf) if ('class ' + leaf) in s else s.find('struct ' + leaf)) + 1
            hm = re.search(r'^[ \t]*(?:class|struct) %s\s*:[^{;]*\{' % re.escape(leaf), s, re.M); bstart = hm.end(); bend = balanced_end(s, hm.end() - 1); body = s[bstart:bend]
            open(npth, 'w').write(s)
        if STUBRENAME and stub != '-':   # NF490 step 3 pilot (R486-4 b): code naming a stand-in member of the stub base names the header's member at that offset
            sl, serr = layout(hp, stub); bmap = base_field_map(npth, base); allb = {n for ns_ in bmap.values() for n in ns_}
            t2 = s
            for off, name, what in sl.get('fields', []):
                if name in allb or re.match(r'_?_?pad', name): continue
                if not re.search(r'(?<=->)%s\b|(?<=\.)%s\b' % (re.escape(name), re.escape(name)), re.sub(r'//[^\n]*', '', t2)) and not re.search(r'(?<![\w.:>])%s\b' % re.escape(name), re.sub(r'//[^\n]*', '', t2)): continue
                c = bmap.get(off, [])
                if len(c) != 1: raise AssertionError('STUBRENAME: stub member %s@0x%x is used and the header base has %s at that offset' % (name, off, c or 'no field'))
                if re.search(r'[\w\]>*&]\s+\**%s\s*(\[[^\]]*\])?\s*[;=]' % re.escape(name), re.sub(r'//[^\n]*', '', t2)):
                    raise AssertionError('STUBRENAME: %s is still declared elsewhere in the row' % name)
                t2 = re.sub(r'(?<![\w.:>])%s\b|(?<=->)%s\b|(?<=\.)%s\b' % ((re.escape(name),) * 3), c[0], t2); stubren.append('%s->%s@0x%x' % (name, c[0], off))
            if stubren:
                s = t2; open(npth, 'w').write(s)
                hm = re.search(r'^[ \t]*(?:class|struct) %s\s*:[^{;]*\{' % re.escape(leaf), s, re.M); bstart = hm.end(); bend = balanced_end(s, hm.end() - 1); body = s[bstart:bend]
        nl0, nerr0 = layout(npth, QUAL.get(a, leaf))   # without a pad: where the first kept field lands after every base (MI-safe)
        pad = ''
        if keep and not nerr0:
            got = [o for o, n, _ in nl0.get('fields', []) if n == keep[0][1]]
            if got and keep[0][0] > got[0]:
                pad = '\n    unsigned char _pad_0x%x[0x%x - 0x%x];   // NF490: the derived model\'s bytes from the end of its bases\n' % (got[0], keep[0][0], got[0])
        s = s[:bstart] + pad + body + s[bend:]
        open(npth, 'w').write(s)
        nl, nerr = layout(npth, QUAL.get(a, leaf))
        empty = not hl.get('fields') and hl.get('size') == 1   # NF484: HEAD local model is an empty class (no bytes modelled)
        ok = not nerr and (nl.get('size') == hl.get('size') or empty) and all(any(o == ko and n == kn for o, n, _ in nl['fields']) for ko, kn, _ in keep)
        # R483-1 checks
        r1 = []
        if chained:
            cok, cev = chain_layout_check(a, chained, npth)
            r1.append(('chain-dropped ' if cok else 'FAIL chain ') + '; '.join(cev))
            if not cok: ok = False
        if ok:
            r1 += r483_checks(a, leaf, base, hp, npth, s, drop, bsz, r)
            if any(x.startswith('FAIL') for x in r1): ok = False
        ev = 'HEAD sizeof %s fields %s\nNEW  sizeof %s fields %s\nsizeof(base) %s dropped %s\nnew errors: %s\nR483-1: %s\n' % (
            hl.get('size'), [(hex(o), n) for o, n, _ in hl.get('fields', [])], nl.get('size'), [(hex(o), n) for o, n, _ in nl.get('fields', [])],
            hex(bsz), [n for _, n, _ in drop], nerr[:5], ' | '.join(r1))
        if PLACEHOLDER and placeholders: ev += 'R484-4 placeholder virtuals dropped: %s\n' % placeholders; r1.append('placeholder-virtuals-dropped%s' % placeholders)
        if stubren: ev += 'NF490 stub-member respell (code names the header base member at the same offset): %s\n' % stubren; r1.append('stub-member-respelt%s' % stubren)
        if BASEDROPPED: ev += 'NF490 base callee declaration dropped (route B): %s\n' % BASEDROPPED; r1.append('base-callee-decl-dropped%s' % BASEDROPPED)
        if renamed: ev += 'R483-1 renames (code names the header member): %s\n' % renamed; r1.append('renamed-to-header-member%s' % renamed)
        open(B + '/evidence/layout_%s.txt' % a, 'w').write(ev)
        open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(s)
        shutil.copy(nf.src_of(a), B + '/orig/rows/%s.cpp' % a)
        t = nf.test_of(a)
        if t and t.exists(): shutil.copy(t, B + '/orig/tests/%s_test.cpp' % a)
        rep.write('%s\t%s\t%s\n' % (a, ('EMPTY_MODEL_OK' if empty else 'LAYOUT_OK') if ok else ('R483_FAIL' if r1 and not nerr else 'LAYOUT_FAIL'), ('; '.join(nerr[:2]) if nerr else 'size %s->%s drop %s; %s' % (hl.get('size'), nl.get('size'), [n for _, n, _ in drop], ' | '.join(r1)))))
        print(a, 'OK' if ok else 'FAIL', nerr[:1])
    except Exception as ex:
        if os.environ.get("TB") == "1": import traceback; traceback.print_exc()
        rep.write('%s\tGEN_FAIL\t%s\n' % (a, str(ex)[:300])); print(a, 'GEN_FAIL', str(ex)[:200])
