#!/usr/bin/env python3
"""classify.py TDIR : GEN2 step 1 classes from tmatch.py output (TDIR/HITS.tsv, SIZES.tsv). Names are demangled with llvm-undname.
A hit is one exact masked-body match (catalog size) of the candidate with a named donor / retail function. Keys = (X, member) with X
the class (template name without arguments; STLport containers folded onto their implementation base: map/set -> _Rb_tree,
list -> _List_base, vector -> _Vector_base, deque -> _Deque_base, since the container member is the base member inlined).
Classes:
  i    no exact hit, or the body is shorter than MINLEN (12) bytes (a generic shape names nothing)
  GX   hits that name different members / classes, non-template or mixed (a generic shape): stays a generated candidate
  K    one non-template known function / member (name evidence): agent list
  G    every hit is a scalar / vector deleting destructor (??_G / ??_E of many classes): held for a ruling
  T    every hit is one template member X<T>::m -> ii (some evidence fixes T: agent list) / iii (nothing does: generated)
  Q    template hits only, but several (X, m) keys: a question for main (with ii / iii evidence as for T)
T evidence (any one makes ii): vftable slot; a binder at the current census sha (landed caller row whose pair targets the address);
a proven-named caller whose own name spells an X<...> instance, or whose class has an Ego_r member typed X<...>; a proven-named callee
or data reference of the body spelling an X<...> instance; a run neighbour (+-4 starts) whose proven / descriptive name spells one.
Flags (not evidence, listed for main): named_caller (a proven-named caller with no typed member), named_ref (a proven-named callee/data)."""
import os, sys, csv, json, pickle, collections, re, bisect, subprocess, hashlib, gzip
S = os.environ['S']; TD = sys.argv[1]; W = os.environ.get('W', S + '/wt_gen1')
MINLEN = int(os.environ.get('MINLEN', '12'))
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map')
os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ.get('FABLE_EXE') or S + '/dl/game/Fable The Lost Chapters/Fable.exe')
idx = pickle.load(open(os.environ.get('IDX', S + '/gen1/idx_new/idx.pkl'), 'rb'))
ss = idx['ss']; xcall = idx['xcall']
trk = json.load(open(S + '/census/out/trk/real.json'))
cand = {r['address']: r for r in csv.DictReader(open(os.environ.get('CAND', S + '/gen1/CANDIDATES.tsv')), delimiter='\t')}
sizes = {r['address']: r for r in csv.DictReader(open(TD + '/SIZES.tsv'), delimiter='\t')}
PROVEN = ('agree_pdb', 'agree_std', 'rtti_identified')
NAMED = PROVEN + ('agree_descriptive',)
FAM = {'map': '_Rb_tree', 'set': '_Rb_tree', 'multimap': '_Rb_tree', 'multiset': '_Rb_tree', 'list': '_List_base', 'vector': '_Vector_base',
       'deque': '_Deque_base', 'hash_map': '_Hashtable', 'hash_set': '_Hashtable'}
FAMR = collections.defaultdict(set)
for k, v in FAM.items(): FAMR[v].add(k)
hits = collections.defaultdict(list); shapehits = collections.defaultdict(list)   # shapehits: also the callee-conflict hits (shape only)
for r in csv.DictReader(open(TD + '/HITS.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    if r['match'] == 'exact': hits[r['address']].append(r)
    if r['match'] in ('exact', 'conflict'): shapehits[r['address']].append(r)
# ---- demangling
DEM = {}
def undname(names):
    todo = sorted({n for n in names if n and n not in DEM and n.startswith('?')})
    for n in names:
        if n and not n.startswith('?'): DEM.setdefault(n, n.lstrip('_@').split('@')[0])
    for i in range(0, len(todo), 5000):
        ch = todo[i:i + 5000]
        p = subprocess.run(['llvm-undname'], input='\n'.join(ch) + '\n', capture_output=True, text=True)
        lines = p.stdout.split('\n'); k = 0
        # output: for each input, the input line then the result (or 'error: ...'), then a blank line
        blocks = p.stdout.split('\n\n')
        for b in blocks:
            q = b.strip('\n').split('\n')
            if len(q) >= 2 and q[0] in ch: DEM[q[0]] = '' if q[1].startswith('error') else q[1]
def split_top(s, sep='::'):
    out, d, bt, cur, i = [], 0, False, '', 0
    while i < len(s):
        c = s[i]
        if c == '`': bt = True
        elif c == "'" and bt: bt = False
        elif not bt and c == '<': d += 1
        elif not bt and c == '>': d -= 1
        if not bt and d == 0 and s.startswith(sep, i): out.append(cur); cur = ''; i += len(sep); continue
        cur += c; i += 1
    out.append(cur); return out
def parse(nm):
    """(X, member, targs, is_template, class_full) of a decorated name, or None"""
    d = DEM.get(nm, '')
    if not d: return None
    s = d.strip()
    while s.endswith(' const') or s.endswith(' volatile'): s = s.rsplit(' ', 1)[0]
    if not s.endswith(')'): return None
    dep = 0; i = len(s) - 1
    while i >= 0:
        if s[i] == ')': dep += 1
        elif s[i] == '(':
            dep -= 1
            if dep == 0: break
        i -= 1
    q = s[:i]; j = len(q) - 1; ad = 0; bt = False
    while j >= 0:
        c = q[j]
        if c == "'" and not bt: bt = True
        elif c == '`' and bt: bt = False
        elif not bt:
            if c == '>': ad += 1
            elif c == '<': ad -= 1
            elif c == ' ' and ad == 0: break
        j -= 1
    parts = split_top(q[j + 1:])
    if len(parts) < 2: return ('', parts[0].split('<')[0], '', False, '')
    m = parts[-1]; xf = parts[-2]; X = xf.split('<')[0]; targs = xf[len(X) + 1:-1] if '<' in xf else ''
    mb_ = m.split('<')[0] if not m.startswith('`') else m.strip("`'")
    if mb_.startswith('~'): mb_ = 'dtor'
    elif mb_ == X: mb_ = 'ctor'
    return (X, mb_, targs, '<' in xf, '::'.join(parts[:-1]))
def famof(X): return FAM.get(X, X)
def inst_in(nm, fams):
    """X-family template instance spelt anywhere in the demangled nm: 'X<args>' text, or ''"""
    d = DEM.get(nm, '')
    for X in fams:
        for x in {X} | FAMR.get(X, set()):
            k = d.find(x + '<')
            while k > 0 and (d[k - 1].isalnum() or d[k - 1] == '_'): k = d.find(x + '<', k + 1)
            if k >= 0:
                dep = 0; e = k + len(x)
                while e < len(d):
                    if d[e] == '<': dep += 1
                    elif d[e] == '>':
                        dep -= 1
                        if dep == 0: break
                    e += 1
                return d[k:e + 1]
    return ''
def nm_of(a, ok=PROVEN):
    v = trk.get(a)
    return (v.get('self_leaf') or v.get('pdb_spelling') or '') if v and v.get('status') in ok else ''
# ---- binders at the current census sha
CACHE = os.environ.get('CENSUS_CACHE', S + '/census/cache')
cidx = collections.defaultdict(set)
for f in os.listdir(CACHE):
    q = f.split('.')
    if len(q) >= 3: cidx[q[0]].add(q[1])
landed = {}
for l in open(S + '/census/out/census/LANDED_STATE.tsv').read().split('\n')[1:]:
    p = l.split('\t')
    if len(p) >= 6 and p[4]: landed[p[0]] = p[4]
want = set(cand)
binders = collections.defaultdict(list); stale = 0
for a, src in landed.items():
    fp = os.path.join(W, src)
    try: h = hashlib.sha1(open(fp, 'rb').read()).hexdigest()
    except OSError: continue
    if h not in cidx.get(a, ()): stale += 1; continue
    for l in open('%s/%s.%s.tsv' % (CACHE, a, h)).read().split('\n')[1:]:
        q = l.split('\t')
        if len(q) >= 2 and q[1] in want and a != q[1]: binders[q[1]].append((a, q[0]))
print('binder scan: landed rows', len(landed), 'stale (not at current sha)', stale, flush=True)
# ---- Ego_r typed members: class -> [(member, type)]
members = collections.defaultdict(list)
for l in open(W + '/ghidra_out/struct_layouts_egor.tsv', errors='replace'):
    if l.startswith('@'): continue
    p = l.rstrip('\n').split('\t')
    if len(p) >= 5: members[p[0]].append((p[4], p[3]))
def typed_member(cls, fams):
    out = []
    for key in (cls, cls.split('::')[-1]):
        for mn, ty in members.get(key, []):
            for X in fams:
                for x in {X} | FAMR.get(X, set()):
                    if re.search(r'(^|[^\w])' + re.escape(x) + '<', ty): out.append('%s::%s %s' % (key, mn, ty[:70]))
        if out: break
    return out
# ---- collect every name we need demangled
allnames = set()
for a, hs in shapehits.items():
    for h in hs: allnames |= set(h['names'].split(' '))
refs_of = {}
for a in cand:
    A = int(a, 16); n = int(sizes[a]['catalog_size'] or sizes[a]['extent'] or 0)
    _, rf, _ = mb.mask(R, A, n) if n else (b'', [], 0)
    refs_of[a] = sorted(set('%08x' % x for x in rf))
    for x in refs_of[a]: allnames.add(nm_of(x))
    for site, kind, c in xcall.get(A, []):
        if c: allnames.add(nm_of('%08x' % c))
    i = bisect.bisect_left(ss, A)
    for j in range(max(0, i - 4), min(len(ss), i + 5)): allnames.add(nm_of('%08x' % ss[j], NAMED))
for a in cand:
    for b, sp in binders.get(a, []): allnames.add(sp)
undname(allnames)
step2 = {}
if os.path.exists(TD + '/STEP2.tsv'):
    for r in csv.DictReader(open(TD + '/STEP2.tsv'), delimiter='\t'): step2[r['address']] = r
print('demangled', len(DEM), flush=True)
def gstruct(a, sz):
    """the compiler's deleting-destructor epilogue: test byte ptr [esp+8], 1 (the flags argument) and a ret 4"""
    ins = list(mb.MD.disasm(R.code(int(a, 16), sz), int(a, 16)))
    return any(i.mnemonic == 'test' and i.op_str in ('byte ptr [esp + 8], 1', 'byte ptr [ebp + 8], 1') for i in ins) and \
        any(i.mnemonic == 'ret' and i.op_str == '4' for i in ins)
def gshape(a):
    """every shape hit (callee check ignored) is a scalar / vector deleting destructor: the compiler's ??_G of some class"""
    ms = set()
    for h in shapehits.get(a, []):
        src = h['src'].split(':', 1)[-1]
        for x in h['names'].split(' '):
            pz = parse(x)
            if src in ('agree_descriptive', 'rtti_identified') and not (pz and pz[3]): continue
            if pz and pz[0]: ms.add(pz[1])
    return bool(ms) and ms <= {'scalar deleting dtor', 'vector deleting dtor'}
out = []; fam = collections.defaultdict(collections.Counter)
for a, r in cand.items():
    A = int(a, 16); sz = int(sizes[a]['catalog_size'] or sizes[a]['extent'] or 0)
    ex = hits.get(a, [])
    keys = collections.defaultdict(set); nonmem = set(); srcs = collections.Counter()
    for h in ex:
        src = h['src'].split(':', 1)[-1] if h['src'].startswith('R:') else h['src']
        ks = set()
        for x in h['names'].split(' '):
            pz = parse(x)
            if src in ('agree_descriptive', 'rtti_identified') and not (pz and pz[3]): continue      # a made-up descriptive / stand-in self is no oracle
            if pz and pz[0]: ks.add((famof(pz[0]), pz[1], pz[3]))
            elif x and not x.startswith('proc:') and x != '?': nonmem.add(DEM.get(x) or x)
        for k in ks: keys[k].add(src)
        srcs[h['src'].split(':')[0]] += 1
    tk = {k for k in keys if k[2]}; nk = {k for k in keys if not k[2]}
    mems = {k[1] for k in keys}
    if sz >= MINLEN and ((gshape(a) and (not keys or mems <= {'scalar deleting dtor', 'vector deleting dtor'})) or (not tk and gstruct(a, sz))): cls = 'G'
    elif not ex: cls = 'i'
    elif sz < MINLEN: cls = 'i'
    elif keys and mems <= {'scalar deleting dtor', 'vector deleting dtor'}: cls = 'G'
    elif tk and not nk: cls = 'T' if len(tk) == 1 else 'Q'
    elif not tk and len(nk) == 1 and not nonmem: cls = 'K'
    elif not keys and len(nonmem) == 1: cls = 'K'
    else: cls = 'GX'
    s2 = step2.get(a)
    if s2 and (s2['matches'] != '-' or ('_Rb_tree', 'clear', True) in keys):
        # step 2: a tree clear (body = the CX1_RTREECLEAR_1 clears, or a template hit on _Rb_tree::clear); a non-template proven body that
        # inlines the same clear (CIndexList::Clear) does not make the shape generic
        cls = 'T'; tk = {('_Rb_tree', 'clear', True)}; mems = {'clear'}
    ev = []; flags = []
    if s2 and s2['class'] == 'ii': ev.append('step2 named _M_erase ' + s2['named_callee'][:80])
    if cls in ('T', 'Q'):
        fams = sorted({k[0] for k in tk})
        if r['vft_slots']: ev.append('vft:' + r['vft_slots'][:80])
        for b, sp in binders.get(a, []):
            ia = inst_in(sp, fams)
            if ia: ev.append('binder %s spells %s' % (b, ia[:80]))
            else: flags.append('binder_other %s %s' % (b, sp[:60]))
        for site, kind, c in xcall.get(A, []):
            if not c: continue
            cn = nm_of('%08x' % c)
            if not cn: continue
            ia = inst_in(cn, fams)
            if ia: ev.append('caller %08x spells %s' % (c, ia[:80])); continue
            pz = parse(cn)
            tm = typed_member(pz[4], fams) if pz and pz[4] else []
            if tm: ev.append('caller %08x member %s' % (c, tm[0]))
            else: flags.append('named_caller %08x' % c)
        for x in refs_of[a]:
            xn = nm_of(x)
            if not xn: continue
            ia = inst_in(xn, fams)
            if ia: ev.append('ref %s spells %s' % (x, ia[:80]))
            else: flags.append('named_ref %s' % x)
        i = bisect.bisect_left(ss, A)
        for j in list(range(max(0, i - 4), i)) + list(range(i + 1, min(len(ss), i + 5))):
            nn = nm_of('%08x' % ss[j], NAMED)
            ia = inst_in(nn, fams) if nn else ''
            if ia: ev.append('run %08x %s %s' % (ss[j], trk['%08x' % ss[j]]['status'], ia[:80]))
        # Q2 ruling (35870614a5): run evidence alone counts only when the row is sandwiched between the nearest named neighbours on both
        # sides spelling the same instance; one-sided / differing runs make the row iii, with the neighbour named in the note
        strong = [e for e in ev if not e.startswith('run ')]
        runs = [e for e in ev if e.startswith('run ')]
        sand = ''
        if runs and not strong:
            bef = [(A - int(e.split(' ')[1], 16), e.split(' ', 3)[3]) for e in runs if int(e.split(' ')[1], 16) < A]
            aft = [(int(e.split(' ')[1], 16) - A, e.split(' ', 3)[3]) for e in runs if int(e.split(' ')[1], 16) > A]
            if bef and aft and min(bef)[1] == min(aft)[1]: sand = 'sandwich'
            else: flags.append('run_neighbour ' + runs[0][4:90])
        sub = 'ii' if strong or sand else 'iii'
        if sand: ev.insert(0, 'SANDWICH')
    else: sub = ''
    desc_only = [('%s::%s' % (k[0], k[1])) for k, s_ in keys.items() if s_ <= {'agree_descriptive'}]
    fam[r['self']][cls + ('/' + sub if sub else '')] += 1
    out.append((a, r['self'], str(sz), cls, sub, ','.join(sorted(mems))[:200], ' | '.join(sorted('%s::%s%s[%s]' % (k[0], k[1], '<T>' if k[2] else '', ','.join(sorted(v))) for k, v in keys.items()))[:500],
                ' '.join('%s=%d' % kv for kv in sorted(srcs.items())), ' ; '.join(desc_only)[:200], ' ; '.join(sorted(set(ev)))[:700],
                ' ; '.join(sorted(set(flags)))[:300], ' ; '.join(sorted(nonmem))[:200]))
# re-classifications made by hand-checked comparison before a census refresh lets tmatch see the new oracles (RECLASS.tsv)
if os.path.exists(TD + '/RECLASS.tsv'):
    rc = {r['address']: r for r in csv.DictReader(open(TD + '/RECLASS.tsv'), delimiter='\t')}
    # GEN3: optional column members; members / keys '-' keep the step 1 values (sub change only, e.g. a self-contradicting sandwich, fca37aa2b9)
    def _m(x, r): m = r.get('members') or 'operator=='; return x[5] if m == '-' else m
    def _k(x, r): return x[6] if r['keys'] in ('', '-') else r['keys']
    out = [((x[0], x[1], x[2], rc[x[0]]['class'], rc[x[0]]['sub'], _m(x, rc[x[0]]), _k(x, rc[x[0]]), x[7], x[8] if rc[x[0]]['keys'] in ('', '-') else '',
             'RECLASS: ' + rc[x[0]]['basis_note'], rc[x[0]]['flags'] or x[10], x[11]) if x[0] in rc else x) for x in out]
    fam = collections.defaultdict(collections.Counter)
    for x in out: fam[x[1]][x[3] + ('/' + x[4] if x[4] else '')] += 1
with open(TD + '/CLASSES.tsv', 'w') as f:
    f.write('address\tself\tsize\tclass\tsub\tmembers\tkeys\tsources\tdescriptive_only_keys\tT_evidence\tflags\tnonmember_names\n')
    for x in sorted(out, key=lambda x: (x[1], x[0])): f.write('\t'.join(x) + '\n')
tot = collections.Counter(x[3] + ('/' + x[4] if x[4] else '') for x in out)
print('TOTAL', dict(sorted(tot.items())))
for f_, c in sorted(fam.items(), key=lambda kv: -sum(kv[1].values())):
    print('%4d %-62s %s' % (sum(c.values()), f_[:62], ' '.join('%s=%d' % kv for kv in sorted(c.items()))))
