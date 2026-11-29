#!/usr/bin/env python3
"""triage483.py: NF483 Part B triage of input/SELF_FLIP_POOL.tsv (no edits, no compiles).
Per pool row: class C / method M from the landed self; RTTI base chain (ghidra_out/rtti_bases.tsv, bases at offset 0 in order);
where the row's model of C lives (row .cpp / an included rebuild/include/candidates header / an engine header); for C and every base,
the engine header's `virtual ... M(` declarations and the #if guard macros on them; whether each guard macro is a landed opt-in
(#defined by some landed row source under rebuild/src/compiled). Classes:
  a  : the row's own local model of C exists; a BASE's engine header declares virtual M under no guard or landed opt-ins only (route B)
  b  : local model, no engine header for C or any base declares M at all, and none exists for C (adding `virtual` grows a stand-in vftable)
  c  : C or a base has an engine header, but no landed opt-in declares virtual M (header port)
  d  : anything else (reason)
Writes TRIAGE.tsv and work/triage_counts.tsv."""
import os, re, csv, sys, collections, glob
R = '/home/user/FableDecomp'; A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INC = os.path.join(R, 'rebuild/include'); SRC = os.path.join(R, 'rebuild/src/compiled')
# landed opt-ins: macros #defined in landed row sources
landed = collections.Counter()
for f in glob.glob(SRC + '/**/*.cpp', recursive=True):
    try: t = open(f, encoding='utf-8', errors='replace').read()
    except Exception: continue
    for m in re.finditer(r'^\s*#\s*define\s+(FABLE_\w+)', t, re.M): landed[m.group(1)] += 1
bases = {}
for r in csv.DictReader(open(os.path.join(R, 'ghidra_out/rtti_bases.tsv')), delimiter='\t'):
    ch = [x.rsplit('@', 1) for x in r['all'].split(';') if x]
    bases.setdefault(r['class'], [b for b, o in ch if o == '0'])   # primary chain only (offset 0); secondary bases are not route B
def hdr_of(cls):
    for n in (cls.replace('::', '_'), cls.split('::')[-1]):   # leaf-only fallback (CModeStandBase.h)
        p = os.path.join(INC, 'engine', n + '.h')
        if os.path.exists(p): return p
    return None
_hc = {}
def virt_decls(h, M):
    """[(line_no, text, [guard macros], negated?)] for lines declaring M; virtual flag per line"""
    key = (h, M)
    if key in _hc: return _hc[key]
    out = []; stack = []; first = True; guard = None
    for i, l in enumerate(open(h, encoding='utf-8', errors='replace'), 1):
        if first and re.match(r'\s*#\s*ifndef\s+(\w+)', l):
            guard = re.match(r'\s*#\s*ifndef\s+(\w+)', l).group(1); first = False; stack.append(('guard', guard)); continue
        if re.match(r'\s*#', l): first = False
        s = l.strip()
        m = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', s)
        if m:
            k, rest = m.group(1), m.group(2)
            if k in ('ifdef', 'ifndef', 'if'):
                stack.append((k, rest.strip()))
            elif k in ('elif', 'else'):
                if stack: stack[-1] = ('else-of-' + stack[-1][0], stack[-1][1])
            elif k == 'endif' and stack: stack.pop()
            continue
        if re.search(r'(?<![\w~])%s\s*\(' % re.escape(M), s):
            out.append((i, s, [x for x in stack if x[0] != 'guard'], 'virtual' in s))
    _hc[key] = out
    return out
def guard_ok(g):
    """every guard is a positive #ifdef / defined() of a landed macro"""
    why = []
    for k, cond in g:
        ms = re.findall(r'FABLE_\w+', cond)
        if k == 'ifdef' and ms:
            if not landed.get(ms[0]): why.append('unlanded ' + ms[0])
        elif k == 'if' and 'defined' in cond:
            for neg, mm in re.findall(r'(!?)\s*defined\s*\(?\s*(FABLE_\w+)', cond):
                if not neg and not landed.get(mm): why.append('unlanded ' + mm)
        elif k == 'ifndef' or k.startswith('else-of-'):
            why.append('negated guard %s %s' % (k, cond[:60]))
        else: why.append('guard %s %s' % (k, cond[:60]))
    return why
def includes(f, seen=None, depth=0):
    seen = seen if seen is not None else []
    if depth > 4: return seen
    try: t = open(f, encoding='utf-8', errors='replace').read()
    except Exception: return seen
    for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', t, re.M):
        for base in (os.path.dirname(f), INC, os.path.join(R, 'rebuild'), SRC):
            p = os.path.normpath(os.path.join(base, m.group(1)))
            if os.path.exists(p):
                if p not in seen:
                    seen.append(p); includes(p, seen, depth + 1)
                break
    return seen
def local_model(text, leaf):
    m = re.search(r'^[ \t]*(class|struct)\s+(?:__declspec\([^)]*\)\s*)?%s\s*(:[^{;]*)?\{' % re.escape(leaf), text, re.M)
    return m
# who #includes a row source (Option S thin rows include an owner .cpp)
inc_by = collections.Counter()
for f in glob.glob(SRC + '/**/*.cpp', recursive=True):
    try: t = open(f, encoding='utf-8', errors='replace').read()
    except Exception: continue
    for m in re.finditer(r'^\s*#\s*include\s+"[^"]*?([^"/]+\.cpp)"', t, re.M): inc_by[m.group(1)] += 1
def includers_of(hbase):
    """landed row sources that #include "engine/<hbase>" (define-block witnesses)"""
    out = []
    for f in LANDED:
        t = LTXT[f]
        if ('"engine/%s"' % hbase) in t: out.append(f)
    return out
LANDED = glob.glob(SRC + '/**/*.cpp', recursive=True); LTXT = {}
for f in LANDED:
    try: LTXT[f] = open(f, encoding='utf-8', errors='replace').read()
    except Exception: LTXT[f] = ''
def define_block(hbase, guards):
    """the shortest preamble of a landed includer defining every guard: its FABLE_ #define lines and #include lines before the include"""
    best = None
    for f in includers_of(hbase):
        t = LTXT[f]; i = t.find('"engine/%s"' % hbase); pre = t[:i]
        defs = re.findall(r'^\s*#\s*define\s+(FABLE_\w+)', pre, re.M)
        if not all(g in defs for g in guards): continue
        lines = [l for l in (pre + t[i:].split('\n', 1)[0]).split('\n') if re.match(r'\s*#\s*(define\s+FABLE_\w+|include\s+[<"])', l)]
        lines = [re.sub(r'\s*//.*$', '', l) for l in lines]
        if best is None or len(lines) < len(best[1]): best = (os.path.relpath(f, SRC), lines)
    return best
rows = list(csv.DictReader(open(os.path.join(A, 'input/SELF_FLIP_POOL.tsv')), delimiter='\t'))
nf481 = set(open(os.path.join(A, 'work/nf481_rows.txt')).read().split())
locks = dict(l.split() for l in open(os.path.join(A, 'work/locks_other.txt')) if l.strip())
OUT = []; BLOCKS = {}
for r in rows:
    a = r['address']; ls = r['landed_self']
    if ls.startswith('??_G'):
        OUT.append([a, 'd', ls[4:].split('@@')[0], '`scalar deleting dtor\'', '', '', 'scalar deleting dtor (??_G non-virtual -> virtual dtor): the flip makes the class polymorphic and emits / changes a ??_7 (R480-2 port)', r['pdb_sets'], 'dtor', '', '', r['retail_vftable_slots']]); continue
    m = re.match(r'\?([^@]+)@(.*?)@@[QIA][AB]E', ls)
    if not m: OUT.append([a, 'd', '', '', '', '', 'unparsed self', r['pdb_sets'], '', '', '', r['retail_vftable_slots']]); continue
    M = m.group(1); parts = m.group(2).split('@'); cls = '::'.join(reversed(parts)); leaf = parts[0]
    src = os.path.join(SRC, r['source'])
    stay = 'NF481 batch row' if a in nf481 else ('lock ' + locks[a] if a in locks else '')
    text = open(src, encoding='utf-8', errors='replace').read() if os.path.exists(src) else ''
    flags = []
    if inc_by.get(os.path.basename(src)): flags.append('included-by-%d' % inc_by[os.path.basename(src)])
    if re.search(r'^\s*#\s*include\s+"[^"]*\.cpp"', text, re.M): flags.append('includes-owner-cpp(OptionS)')
    if r['pdb_sets'] == 'one': flags.append('pdb_sets=one(best-guess)')
    lm = local_model(text, leaf)
    where = 'row' if lm else ''
    if not lm:
        for h in includes(src):
            try: ht = open(h, encoding='utf-8', errors='replace').read()
            except Exception: continue
            if local_model(ht, leaf):
                where = os.path.relpath(h, INC); break
    chain = [cls] + bases.get(cls, [])
    hits = []
    for X in chain:
        h = hdr_of(X)
        if not h: continue
        for ln, s, g, v in virt_decls(h, M):
            hits.append((X, os.path.basename(h), ln, v, guard_ok(g), g))
    base_ok = [x for x in hits if x[0] != cls and x[3] and not x[4]]
    own_ok = [x for x in hits if x[0] == cls and x[3] and not x[4]]
    any_hdr = [X for X in chain if hdr_of(X)]
    lbase = (lm.group(2) or '').strip(': \t\n') if lm else ''
    route = ''; decl = ''; blockw = ''
    # local model's own `virtual` members that are not M (possible non-override slots, R482-1)
    lvirt = []
    if lm:
        body = text[lm.end():]; depth = 1; j = 0
        while j < len(body) and depth:
            depth += {'{': 1, '}': -1}.get(body[j], 0); j += 1
        lvirt = sorted(set(re.findall(r'virtual\s+[^;(]*?(~?\w+)\s*\(', body[:j])))
    if stay: k, why = 'd', 'stay-off: ' + stay
    elif where == 'row' and base_ok:
        x = base_ok[0]; k = 'a'
        guards = sorted({mm for kk, c in x[5] for mm in re.findall(r'FABLE_\w+', c)})
        lb = [t.strip() for t in lbase.split(',') if t.strip()]
        lb0 = re.sub(r'^(public|protected|private)\s+', '', lb[0]) if lb else ''
        xleaf = x[0].split('::')[-1]
        if len(lb) > 1: route = 'B-MI'
        elif not lb: route = 'B-nobase'
        elif lb0 in (x[0], xleaf): route = 'B-stub-same'
        elif lb0.startswith(xleaf) or lb0 in chain: route = 'B-stub-renamed'
        else: route = 'B-otherbase'
        blk = BLOCKS.get((x[1], tuple(guards)))
        if blk is None: blk = BLOCKS[(x[1], tuple(guards))] = define_block(x[1], guards) or ('', [])
        blockw = blk[0] or 'NO-LANDED-INCLUDER'
        decl = '%s|%s' % (x[0], x[1])
        nonov = [v for v in lvirt if v != M and v != '~' + leaf]
        if nonov: flags.append('local-virtuals:' + ','.join(nonov[:6]))
        why = 'route %s: %s declares virtual %s (%s:%d; guards %s); local base `%s`' % (route, x[0], M, x[1], x[2], ','.join(guards) or 'none', lbase or '-')
    elif where == 'row' and own_ok:
        x = own_ok[0]; k = 'a'; route = 'A-own-header'; decl = '%s|%s' % (x[0], x[1])
        why = 'own header only: %s:%d declares virtual %s; no primary-base header does (route A, needs a ruling)' % (x[1], x[2], M)
    elif where and where != 'row':
        k = 'd'; why = 'model of %s lives in shared include %s (its member line is a header change, barred this round)' % (leaf, where)
    elif not where:
        k = 'd'; why = 'no model of %s located in the row or its includes' % leaf
    elif any_hdr:
        uv = [x for x in hits if x[3] and x[4]]
        k = 'c'; why = 'header(s) %s exist; ' % ','.join(os.path.basename(hdr_of(h)) for h in any_hdr[:4]) + (
            ('virtual %s declared only under %s' % (M, '; '.join(uv[0][4]))) if uv else ('no header declares virtual %s' % M))
    else:
        k = 'b'; why = 'no engine header for %s or its primary bases; local model `%s`%s' % (cls, leaf, (' : ' + lbase) if lbase else '')
    OUT.append([a, k, cls, M, where, ';'.join(chain[1:4]), why, r['pdb_sets'], route, decl, blockw + (' ' + ' '.join(flags) if flags else ''), r['retail_vftable_slots']])
with open(os.path.join(A, 'work/triage_pass1.tsv'), 'w') as f:
    f.write('address\tclass_ab\tclass\tmethod\tmodel_at\tbases\treason\tpdb_sets\troute\tdeclaring\tblock_witness_flags\tretail_slots\n')
    for o in OUT: f.write('\t'.join(o) + '\n')
import json
json.dump({'%s|%s' % (k[0], ','.join(k[1])): v for k, v in BLOCKS.items()}, open(os.path.join(A, 'work/blocks.json'), 'w'), indent=0)
c = collections.Counter(o[1] for o in OUT); print(c); print(collections.Counter(o[8] for o in OUT))
