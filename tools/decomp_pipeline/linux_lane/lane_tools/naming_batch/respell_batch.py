#!/usr/bin/env python3
"""respell_batch.py (tools02 G2, PLAN3 section 6): the general form of n06/access_batch.py. The agent writes source edits only; the tool
makes the letters-only edits itself, proves every edited row, and assembles the kit. Run from the repo root of a worktree (never the shared
checkout), lane env sourced (S set), FABLE_ROOT / W pointing at the worktree.

  respell_batch.py prep  KIT.tsv OUT [--auto]        clean worktree: the HEAD tracker record, the object-truth pairs of every owner row at
                                                     HEAD, and (--auto) the letters-only edits (access / const / static letters of a
                                                     declaration inside a local class of the owner's own source; never U / E / M virtual
                                                     letters, never a self const change). Writes OUT/_work/LINES.tsv (one line per
                                                     owner row, target, wrong spelling X, target spelling P) and LEFT.tsv.
  (the agent now edits the remaining rows by hand in the worktree: declaration rewrites, signature lines, local renames)
  respell_batch.py build KIT.tsv OUT [--hand HAND.tsv] [--kit-id ID] [--local-gate] [--headers]
                                                     every row source the worktree changed is proven or reverted, then the kit is written
  --headers (tools02d, S2_HDRA-5): the worktree may also change shared headers (rebuild/include). Every landed row whose source or test
                                                     includes a changed header and preprocesses differently (the gate's step 4b reading,
                                                     lane_merge/equiv_check.py) joins the kit: its HEAD object is compiled against HEAD's
                                                     headers, its new one against the kit's, and it must prove like any owner (a row with
                                                     no kit pair proves with the `$L` map alone). A header cannot be reverted per row, so a
                                                     failing includer stops the build; the headers go into FILES.tsv.

KIT.tsv: a PLAN3 row-range / family kit file (columns address, family, kind, side, route, target_spelling, owner_rows, flags).
HAND.tsv (optional): extra map lines `owner old new target` for edits whose old spelling is not the census pair's (e.g. a renamed local class).

Per edited row (build):
  1. header policy (kit/hdr_gate.py rules): a gained SHARED_HEADER_AVAILABLE / GENERIC_STRUCT warning reverts the row (no new row-local model
     where a shared header exists; PLAN3 route header_test_first lines that would need one go to the header queue);
  2. the HEAD text and the new text are compiled at the row's own path with its catalog flags (cc.py), the rename map is the kit's (X -> P)
     pairs whose X the HEAD object has and whose P the new object has, plus HAND lines, plus the compiler-local `$L` map (kit/lmap.py; the
     landing regenerates it, so RENAME.tsv carries none);
  3. proof: objeq_rename (whole object, 7c). For a self respell whose class model changes, the leaf COMDAT compare (leafeq, 7d) instead,
     with at most two callee pairs (one LEAFEQ.tsv line each; N1_TOOLS5);
  4. second-target refusal (tools01 A3.4 semantics): an external, non-placeholder P already bound at another target reverts the row;
     an X the row binds at two targets reverts it (the rename would move both).
A failed row is restored to HEAD (source and test) and each of its lines goes to LEFT.tsv with the reason.

Kit (OUT): FILES.tsv (+ stage/), OWNERS.tsv, RENAME.tsv, LEAFEQ.tsv, SELF_SYMBOLS.tsv / RENAMED.tsv (self respells), TABLE_CHANGES.tsv
(delete when no binder of (X, T) is left anywhere in the census and (N4_TOOLS1) gate step 3d's orphan census finds no landed definer or
referencer of X outside the kit (else the line stays, DEFINER_KEPT.tsv), rewitness when the table's witness was respelt and others remain, add (P, T)
when absent), HDR_AS_HEAD.txt (owners with header warnings at HEAD), OWNER_DEFINERS.txt (landed rows whose self is a new defined name),
EXPECTED_MOVES.tsv (predicted from the census, then checked by running the tracker on the worktree with the kit's tables applied; a
mismatch is written to FINDINGS.tsv, never copied over the prediction), LEFT.tsv, land_check.sh (the stub, or with --local-gate a copy of
coordinator/kit/land_check.sh plus tools/, for gating before tools02 is applied), README.md (skeleton). The worktree keeps the proven edits."""
import argparse, collections, csv, hashlib, json, os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import census_pairs as CP   # noqa: E402

ROOT = os.getcwd(); S = os.environ.get('S', ''); OUTDIR = ['']
LT = os.path.join(ROOT, 'tools/decomp_pipeline/linux_lane/lane_tools'); CO = os.path.join(LT, 'coordinator'); KT = os.path.join(CO, 'kit')
ACC = re.compile(r'^\?(\w+)@((?:\w+@)+)@([A-Z])([A-E]?)(.*)$')
LET = {'A': ('private', False), 'B': ('private', False), 'C': ('private', True), 'D': ('private', True), 'I': ('protected', False),
       'J': ('protected', False), 'K': ('protected', True), 'L': ('protected', True), 'Q': ('public', False), 'R': ('public', False),
       'S': ('public', True), 'T': ('public', True)}   # (access, static); U..Z / E / M (virtual) are not letters-only edits here
PER_TU = re.compile(r'^(_\$E\d+|\?\$S\d+@|.*\?A0x[0-9a-f]{8}@)')

def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def git(*a): return sh(['git'] + list(a)).stdout
def head_bytes(p):
    r = subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True); return r.stdout if r.returncode == 0 else None
def flags_of(kv): return [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
def cc(src, obj, kv):
    r = sh(['python3', '-I', os.path.join(LT, 'c32x/fx/cc.py'), src, obj] + flags_of(kv))
    return r.returncode == 0 and os.path.exists(obj)
def standin(sym):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
    import naming_status as NS
    return bool(NS.STANDIN.search(sym))
def read_kit(p):
    L = [l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8') if l.strip() and not l.startswith('#')]
    h = L[0]; return [dict(zip(h, r + [''] * (len(h) - len(r)))) for r in L[1:]]

def lines_of(kit, P_):
    """(owner, target, X, P, kind, route, side) for every owner row's object-truth pair at the target whose spelling is not P"""
    out = []
    for k in kit:
        t = k['address'].lower(); P = k.get('target_spelling') or k.get('target_or_best') or ''
        for o in [x.strip().lower() for x in k.get('owner_rows', '').split(',') if x.strip()]:
            xs = sorted({s for s, tt in P_.get(o, []) if tt == t and s != P})
            if o == t and P_.get(o + '#self') and P_[o + '#self'] != P: xs.append(P_[o + '#self'])
            for x in xs: out.append(dict(owner=o, target=t, X=x, P=P, kind=k.get('kind', ''), route=k.get('route', ''), side=k.get('side', ''),
                                         flags=k.get('flags', ''), self=('y' if (o == t and P_.get(o + '#self') == x) else 'n')))
            if not xs: out.append(dict(owner=o, target=t, X='-', P=P, kind=k.get('kind', ''), route=k.get('route', ''), side=k.get('side', ''),
                                       flags=k.get('flags', ''), self='n'))
    return out

def auto_letters(ln, ent, left):
    """the letters-only edit of one line (n06's rule), applied in the worktree; True when the text changed"""
    X, P, o = ln['X'], ln['P'], ln['owner']
    px, pp = ACC.match(X), ACC.match(P)
    if not (px and pp) or px.group(1, 2, 5) != pp.group(1, 2, 5) or px.group(3) not in LET or pp.group(3) not in LET: return False
    (na, nst), (oa, ost) = LET[pp.group(3)], LET[px.group(3)]
    wantc, hadc = pp.group(4) in ('B', 'D'), px.group(4) in ('B', 'D')
    if nst != ost: left.append((ln, 'static letter differs: hand')); return False
    if ln['self'] == 'y' and wantc != hadc: left.append((ln, 'self const change (the definition changes too): hand')); return False
    src = os.path.join(ROOT, 'rebuild/src/compiled', ent[o]['Source']); txt = open(src, newline='').read()
    name, cls = pp.group(1), pp.group(2).split('@')[0]
    regions = []
    for cm in re.finditer(r'\b(class|struct)\s+' + re.escape(cls) + r'\b[^;{]*\{', txt):
        i = cm.end(); d = 1
        while i < len(txt) and d: d += {'{': 1, '}': -1}.get(txt[i], 0); i += 1
        regions.append((cm.end(), i))
    decl = [m for m in re.finditer(r'^([ \t]*)([^\n;{}]*?\b' + re.escape(name) + r'\s*\([^;{}]*\))(\s*const)?\s*;([^\n]*)$', txt, re.M)
            if any(a0 <= m.start() < a1 for a0, a1 in regions)]
    if not decl: left.append((ln, 'no declaration of %s in a local class %s of the owner: hand' % (name, cls))); return False
    cands = []
    for m in decl:
        if bool(m.group(3)) != hadc: continue
        nd = m.group(2) + (' const' if wantc else '') + ';'
        if na != oa: nd = '%s: %s public:' % (na, nd)
        note = '   // naming (PDB access / const): ' + P
        new = txt[:m.start()] + m.group(1) + nd + m.group(4) + ('' if note.strip() in m.group(4) else note) + txt[m.end():]
        if ln['self'] == 'y': new = re.sub(r'^(// Leaf:\s*)' + re.escape(X) + r'(\s*)$', lambda q: q.group(1) + P + q.group(2), new, flags=re.M)
        cands.append(new)
    if not cands: left.append((ln, 'const parse mismatch: hand')); return False
    if len(cands) == 1: open(src, 'w', newline='').write(cands[0]); return True
    # overloads of one name: compile each candidate and keep the one whose object equals the current one under X -> P
    W = os.path.join(OUTDIR[0], '_work', 'ovl'); os.makedirs(W, exist_ok=True); ho = os.path.join(W, o + '.cur.obj')
    if not cc(src, ho, ent[o]): left.append((ln, 'owner does not compile (overload trial)')); return False
    for i, new in enumerate(cands):
        open(src, 'w', newline='').write(new); no = os.path.join(W, '%s.%d.obj' % (o, i)); mf = os.path.join(W, '%s.%d.map' % (o, i))
        if cc(src, no, ent[o]):
            open(mf, 'w').write('old\tnew\n%s\t%s\n' % (X, P) + sh(['python3', os.path.join(KT, 'lmap.py'), ho, no]).stdout)
            if sh(['python3', os.path.join(CO, 'objeq_rename.py'), ho, no, mf]).returncode == 0: return True
    open(src, 'w', newline='').write(txt); left.append((ln, '%d overloads of %s in the local class %s; no single edit passes objeq: hand' % (len(cands), name, cls))); return False

def prep(a):
    st = [l for l in git('status', '--porcelain', '--', 'rebuild').splitlines() if l.strip() and not l[3:].startswith('rebuild/candidates/')]
    if st: sys.exit('prep needs a clean worktree under rebuild/ (found %d changed paths)' % len(st))
    W = os.path.join(a.out, '_work'); os.makedirs(W, exist_ok=True)
    sh(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', W + '/trk0', '--dump-rec', W + '/base.json'], check=True)
    ent = CP.catalog(ROOT); kit = read_kit(a.kit)
    owners = {o.strip().lower() for k in kit for o in k.get('owner_rows', '').split(',') if o.strip()}
    P_, miss = CP.pairs(ROOT, a.cache, ent=ent)
    json.dump({'pairs': {k: v for k, v in P_.items()}, 'miss': miss}, open(W + '/head_pairs.json', 'w'))
    L = lines_of(kit, P_); left = []
    for ln in L:
        if ln['owner'] in miss: left.append((ln, 'owner source has no census cache entry at HEAD (run the census for it first)'))
        elif ln['owner'] not in ent: left.append((ln, 'owner is not a landed row'))
    if a.auto:
        n = 0
        for ln in L:
            if ln['X'] != '-' and ln['owner'] in ent and ln['owner'] not in miss and ln['route'] in ('respell_existing_model', '') and auto_letters(ln, ent, left): n += 1
        print('letters-only edits applied:', n)
    with open(W + '/LINES.tsv', 'w') as f:
        f.write('owner\ttarget\tX\tP\tkind\troute\tside\tself\tflags\n')
        for ln in L: f.write('\t'.join(ln[k] for k in ('owner', 'target', 'X', 'P', 'kind', 'route', 'side', 'self', 'flags')) + '\n')
    write_left(a.out, left, mode='w')
    print('prep: %d kit addresses, %d owner rows, %d lines (%d with no wrong spelling at HEAD), %d left' % (len(kit), len(owners), len(L), sum(l['X'] == '-' for l in L), len(left)))

def write_left(out, left, mode='a'):
    new = not os.path.exists(os.path.join(out, 'LEFT.tsv')) or mode == 'w'
    with open(os.path.join(out, 'LEFT.tsv'), mode) as f:
        if new: f.write('owner\ttarget\tX\tP\treason\n')
        for ln, why in left: f.write('\t'.join([ln['owner'], ln['target'], ln['X'], ln['P'], why]) + '\n')

def _flagstrip(x):   # (PLAN4 tools) the gate's own flag reading: land_check drops /O2 /Oy /W3 anywhere; `none` is the landed spelling of no flags
    return ' '.join(t for t in x.split() if t not in ('/O2', '/Oy', '/W3', 'none'))

def normalize_comments(o, sp, kv, lns, P_):
    txt = open(sp, newline='').read(); orig = txt
    selfm = [ln for ln in lns if ln.get('self') == 'y']
    want = selfm[0]['P'] if selfm else (P_.get(o + '#self') or '')
    m = re.search(r'^// Leaf:[ \t]*(\S*)[^\n]*$', txt, re.M)
    if want.startswith('?'):
        if not m: txt = '// Leaf: %s\n' % want + txt
        elif m.group(1) != want and (not m.group(1).startswith('?') or want.startswith(m.group(1)) or (selfm and m.group(1) == selfm[0].get('X'))):
            txt = txt[:m.start(1)] + want + txt[m.end(1):]   # a plain or cut-short Leaf, or (tools02c, S1_SW1) the full old self of a self respell
    cf = kv.get('CompilerFlags', ''); f = re.search(r'^// Flags:[ \t]*(.*?)[ \t]*$', txt, re.M)   # (N1_TOOLS2) one line: an empty `// Flags:` must not read the next comment line
    if _flagstrip(f.group(1) if f else '') != _flagstrip(cf):
        if f: return 'the source // Flags: line differs from the catalog CompilerFlags (%s v %s): hand' % (f.group(1), cf)
        m = re.search(r'^// Leaf:[^\n]*\n', txt, re.M); i = m.end() if m else 0
        txt = txt[:i] + '// Flags: %s\n' % cf + txt[i:]
    if txt != orig: open(sp, 'w', newline='').write(txt)
    return ''

_PDB = []
def PDB_NAMES():
    if not _PDB:
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
        import naming_status as NS
        _PDB.append(NS.pdb_names())
    return _PDB[0]

def IS_STD(sym):
    """tools02f (G05-2): the tracker's own std / compiler-generated test (naming_status.is_std), so the prediction and the tracker agree."""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
    import naming_status as NS
    return NS.is_std(sym)

def objsyms(path):
    sys.path.insert(0, CO)
    from objeq_rename import coff
    secs, syms = coff(path); return {s['name'] for s in syms.values()}, syms

def header_includers(W, hdrs):
    """tools02d: the landed rows whose source or test reaches a changed header (directly or through up to 3 including headers) and whose
    preprocessed text differs between HEAD's include tree and the worktree's (lane_merge/equiv_check.py, as land_check step 4b reads it)"""
    names = {os.path.basename(h) for h in hdrs}
    for _ in range(3):
        r = sh(['grep', '-rlE', '#include "(engine|libpk|stlport)?/?(%s)"' % '|'.join(re.escape(n) for n in names), 'rebuild/include']).stdout.split()
        names |= {os.path.basename(x) for x in r}
    files = set(sh(['grep', '-rlE', '#include "[^"]*(%s)"' % '|'.join(re.escape(n) for n in names), 'rebuild/src/compiled', 'rebuild/tests']).stdout.split())
    ent = CP.catalog(ROOT); rows = sorted(ad for ad, kv in ent.items() if 'rebuild/src/compiled/' + kv['Source'] in files or 'rebuild/tests/' + kv.get('TestSource', '-') in files)
    # (PLAN4 tools) an Option S thin or fold row compiles another row's file through `#include "../src/compiled/..."`, so the grep above
    # never names it: add every row that includes a reached row source (naming_status.includers_of, transitive)
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
    import naming_status as NS
    lent = NS.landed_rows(); thin = set()
    for f in files:
        if f.startswith('rebuild/src/compiled/'): thin |= set(NS.includers_of(f[len('rebuild/src/compiled/'):], lent))
    rows = sorted(set(rows) | (thin & set(ent)))
    old = os.path.join(W, 'oldinc'); shutil.rmtree(old, ignore_errors=True); os.makedirs(old)
    subprocess.run('git archive HEAD rebuild/include | tar -x -C %s' % old, shell=True, check=True)
    open(os.path.join(W, 'eqrows.txt'), 'w').write('\n'.join(rows) + '\n')
    r = sh(['python3', os.path.join(LT, 'lane_merge/equiv_check.py'), os.path.join(old, 'rebuild/include'), 'rebuild/include', os.path.join(W, 'EQUIV.tsv'), os.path.join(W, 'eqrows.txt')])
    d = {l.split('\t')[0] for l in open(os.path.join(W, 'EQUIV.tsv')).read().splitlines() if l.strip() and not l.startswith(('address', '#'))} if os.path.exists(os.path.join(W, 'EQUIV.tsv')) else set()
    print('--headers: %d includers of %d headers, %d differ' % (len(rows), len(names), len(d)))
    shutil.rmtree(old, ignore_errors=True)
    return {x.lower() for x in d}

def build(a):
    W = os.path.join(a.out, '_work'); ent = CP.catalog(ROOT)
    hp = json.load(open(W + '/head_pairs.json')); P_ = hp['pairs']; P_ = {k: ([tuple(x) for x in v] if isinstance(v, list) else v) for k, v in P_.items()}
    B = CP.binders(P_); base = json.load(open(W + '/base.json'))
    L = [dict(zip(['owner', 'target', 'X', 'P', 'kind', 'route', 'side', 'self', 'flags'], l.rstrip('\n').split('\t'))) for l in open(W + '/LINES.tsv').read().splitlines()[1:]]
    hand = collections.defaultdict(list)
    if a.hand:
        for r in csv.DictReader(open(a.hand), delimiter='\t'): hand[r['owner'].lower()].append((r['old'], r['new'], r['target'].lower()))
    src2a = {'rebuild/src/compiled/' + kv['Source']: ad for ad, kv in ent.items()}; tst2a = {'rebuild/tests/' + kv.get('TestSource', '-'): ad for ad, kv in ent.items()}
    changed = [l[3:] for l in git('status', '--porcelain', '--', 'rebuild/src/compiled', 'rebuild/tests').splitlines() if l[:2].strip() == 'M']
    rows = sorted({src2a[p] for p in changed if p in src2a} | {tst2a[p] for p in changed if p in tst2a})
    hdrs = [l[3:] for l in git('status', '--porcelain', '--', 'rebuild/include').splitlines() if l[:2].strip() == 'M']
    if hdrs and not a.headers: sys.exit('the worktree changes shared headers (%s): build them with --headers' % ' '.join(hdrs[:3]))
    other = [p for p in git('status', '--porcelain', '--', 'rebuild').splitlines() if p[3:] not in changed and p[3:] not in hdrs and not p[3:].startswith('rebuild/candidates/')]
    if other: sys.exit('build handles in-place respells of landed rows (and, with --headers, shared headers) only; other changes: %s' % ' '.join(x[3:] for x in other[:5]))
    eqd = header_includers(W, hdrs) if hdrs else set()   # tools02d: the rows a changed header reaches (their preprocessed text differs)
    rows = sorted(set(rows) | (eqd & set(ent))); a._hdrs = hdrs; hard = []
    tab = [l.split('\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
    tgt_of = collections.defaultdict(set); wit = {}
    for q in tab:
        if len(q) > 2: tgt_of[q[0]].add(q[1]); wit[(q[0], q[1])] = q[2]
    sys.path.insert(0, KT); sys.path.insert(0, CO)
    import hdr_gate as HG
    cat = HG.catalog()
    O = os.path.join(W, 'obj'); os.makedirs(O, exist_ok=True)
    left, ok, renames, leafeq, selfs = [], [], [], [], {}
    for o in rows:
        kv = ent[o]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv.get('TestSource', '-')
        lns = [l for l in L if l['owner'] == o and l['X'] != '-']
        def revert(why):
            for p in (sp, tp):
                if p in changed: subprocess.run(['git', 'checkout', '-q', '--', p])
            for ln in lns or [dict(owner=o, target='-', X='-', P='-')]: left.append((ln, why))
            if o in eqd: hard.append((o, why))   # tools02d: the header still reaches this row
        # 0. comment lines the landing checks read (n06): a full mangled `// Leaf:` (the strict-leaf grade needs one) and a `// Flags:` line
        #    equal to the catalog's CompilerFlags (c32book flags). Comments only: the objects do not change.
        hself = [dict(self='y', X=old, P=new) for old, new, t in hand.get(o, []) if old == (P_.get(o + '#self') or '')]
        why = normalize_comments(o, sp, kv, lns + hself, P_)
        if why: revert(why); continue
        # 1. header policy
        gained = []
        for p in (sp, tp):
            if p not in changed: continue
            hb = head_bytes(p).decode('utf-8', 'replace'); nt = open(p, encoding='utf-8', errors='replace').read()
            gained += sorted(HG.warnings(nt, p, HG.module_of(p, cat)) - HG.warnings(hb, p, HG.module_of(p, cat)))
        if gained: revert('header policy: gains ' + '; '.join(gained)); continue
        # 2. compile HEAD and new at the row's path
        new_txt = open(sp, 'rb').read(); h_txt = head_bytes(sp); ho, no = O + '/%s.head.obj' % o, O + '/%s.new.obj' % o
        hnew = {h: open(h, 'rb').read() for h in hdrs}
        open(sp, 'wb').write(h_txt)
        try:
            for h in hdrs: open(h, 'wb').write(head_bytes(h))   # tools02d: the HEAD object sees HEAD's headers
            okh = cc(sp, ho, kv)
        finally:
            for h in hdrs: open(h, 'wb').write(hnew[h])
        open(sp, 'wb').write(new_txt)
        if not okh: revert('HEAD text does not compile'); continue
        if not cc(sp, no, kv): revert('new text does not compile'); continue
        hs, hsy = objsyms(ho); ns, nsy = objsyms(no)
        # (N1_TOOLS2, N1_IDD-1) an X the new object still names only because it now DEFINES it (every entry has a section; at HEAD it was an
        # undefined reference) counts as respelt: the kit moved the losing name's body into this unit (EXTRA_RULES "A forwarder with its
        # own retail body is a row", Option S), and the row's binding at the target is P
        dfn = lambda sy, x: [s['sec'] > 0 for s in sy.values() if s['name'] == x]
        moved = lambda x: x in ns and all(dfn(nsy, x)) and not any(dfn(hsy, x))
        mp = []; seen = set()
        for ln in lns:
            if ln['X'] in hs and ln['P'] in ns and (ln['X'] not in ns or moved(ln['X'])) and (ln['X'], ln['P']) not in seen: mp.append((ln['X'], ln['P'], ln)); seen.add((ln['X'], ln['P']))
        for old, new, t in hand.get(o, []):
            if (old, new) in seen: continue
            # tools02b (S2_04-1): a HAND line whose old symbol is the owner's own self (census, at HEAD) is the self respell, whatever its target
            # column says; a line with no address target (an inline constructor's pick-any COMDAT, say) only renames inside the object (map only)
            if old == (P_.get(o + '#self') or ''): ln = dict(owner=o, target=o, X=old, P=new, self='y')
            elif not re.fullmatch(r'[0-9a-f]{8}', t or ''): ln = dict(owner=o, target='', X=old, P=new, self='n', maponly='y')
            else: ln = dict(owner=o, target=t, X=old, P=new, self='n')
            mp.append((old, new, ln)); seen.add((old, new))
        if not mp and o not in eqd: revert('no kit pair is respelt in the new object (X still present or P absent)'); continue
        # 4. second-target refusal and one-target X
        bad = ''
        for x, p, ln in mp:
            xt = {t for s, t in P_.get(o, []) if s == x}
            if len(xt) > 1: bad = '%s is bound at %d targets in this row (the rename would move all)' % (x[:60], len(xt)); break
            if ln.get('maponly'): continue
            far = tgt_of.get(p, set()) - {ln['target']}
            if far and not PER_TU.match(p) and not standin(p): bad = 'second target: %s is already bound at %s' % (p[:60], ','.join(sorted(far)[:3])); break
        if bad: revert(bad); continue
        # 3. proof
        mf = O + '/%s.map' % o
        lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no]).stdout
        open(mf, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % (x, p) for x, p, _ in mp) + lm)
        r = sh(['python3', os.path.join(CO, 'objeq_rename.py'), ho, no, mf]); proof = 'objeq'
        if r.returncode != 0:
            selfm = [(x, p) for x, p, ln in mp if ln.get('self') == 'y']; calls = [(x, p) for x, p, ln in mp if ln.get('self') != 'y']
            hs = P_.get(o + '#self') or ''
            if not selfm and len(calls) in (1, 2) and hs and hs not in {x for x, _ in calls}:
                selfm = [(hs, hs)]   # (N1_IDB; PLAN4 tools, P4B_STL2 / P4B_R7FIX2) a binder whose class model changes: the unchanged self's COMDAT under one or two call pairs
            if len(selfm) == 1 and len(calls) <= 2:   # (N1_TOOLS5, N1_K6P) up to two callee pairs: gate step 7d reads every LEAFEQ line
                lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % c for c in calls) + lm)
                r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), ho, no, selfm[0][0], selfm[0][1], lf])
                if r2.returncode == 0: proof = 'leafeq'
                else: revert('objeq_rename and leafeq fail: ' + (r.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
            else: revert('objeq_rename fails: ' + (r.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
        # 5. pk_all --leaf (land_check step 5 for an owner): a NEQ pick-any copy the new object has and HEAD's lacks under the map is gained
        #    (n06 dropped 0x00599D5C / 0x0066BDF0 for this: a same-TU callee copy NEQ at HEAD under the old name reads as gained under the new)
        sm = dict((x, p) for x, p, _ in mp); hl = P_.get(o + '#self') or ''; nl = sm.get(hl, hl)
        pk = os.path.join(LT, 'pk_all/pk_all.py')
        hk = sh(['python3', '-I', '-B', pk, ho, o, '--leaf=' + hl, '--tsv']).stdout; nk = sh(['python3', '-I', '-B', pk, no, o, '--leaf=' + nl, '--tsv']).stdout
        neq = lambda txt, m: {(q[2], m.get(q[-1], q[-1])) for q in (l.split('\t') for l in txt.splitlines()) if q and q[0] == 'NEQ' and len(q) > 2}
        gained = sorted(neq(nk, {}) - neq(hk, {}))   # not mapped: a NEQ copy the respell renames counts as gained (n06's reading of the gate)
        # (N1_TOOLS2) a moved X (its body now defined here) is read by pk_all against X's HEAD address, the target it no longer names; its
        # own retail address is a new row of the kit, which the shared gate's step 5 grades with the kit's SELF_SYMBOLS applied
        mvd = {x for x, p, ln in mp if moved(x)}
        gained = [g for g in gained if g[1] not in mvd]
        if gained: revert('pk_all: NEQ pick-any copy %s @ %s in this TU is new under its name (HEAD debt renamed: it needs its own fix first, or a replace line and a coordinator call)' % (gained[0][1][:70], gained[0][0])); continue
        ok.append(o)
        for x, p, ln in mp:
            renames.append((x, p, o, ln['target'], ln.get('self') == 'y'))
        if proof == 'leafeq':
            selfm = [(x, p) for x, p, ln in mp if ln.get('self') == 'y']; calls = [(x, p) for x, p, ln in mp if ln.get('self') != 'y']
            if not selfm: selfm = [(hl, hl)]   # (N1_IDB) binder leafeq: head_leaf = new_leaf = the unchanged self
            for c in (calls or [()]): leafeq.append((o, selfm[0][0], selfm[0][1]) + tuple(c))   # one LEAFEQ line per callee pair
        for x, p, ln in mp:
            if ln.get('self') == 'y': selfs[o] = (x, p)
    if hard: sys.exit('--headers: the changed headers reach rows that do not prove (%s); fix the headers or the rows and build again'
                      % '; '.join('%s: %s' % (o, w[:100]) for o, w in hard[:5]))
    # lines of rows the agent never edited
    for ln in L:
        if ln['X'] != '-' and ln['owner'] not in rows and ln['owner'] not in {l[0]['owner'] for l in left}: left.append((ln, 'not edited'))
    assemble(a, ent, L, ok, renames, leafeq, selfs, B, tab, wit, base, left)

def assemble(a, ent, L, ok, renames, leafeq, selfs, B, tab, wit, base, left):
    out = a.out; kid = a.kit_id or os.path.basename(os.path.abspath(out))
    for d in ('stage', 'logs'): os.makedirs(os.path.join(out, d), exist_ok=True)
    sha = lambda b: hashlib.sha1(b).hexdigest()
    files = []
    for o in ok:
        kv = ent[o]
        for p in ('rebuild/src/compiled/' + kv['Source'], 'rebuild/tests/' + kv.get('TestSource', '-')):
            if not os.path.exists(p) or head_bytes(p) == open(p, 'rb').read(): continue
            d = open(p, 'rb').read(); dst = os.path.join(out, 'stage', p); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(d)
            files.append((p, sha(d), str(d.count(b'\n') + (0 if d.endswith(b'\n') else 1)), 'stage/' + p, 'replace', sha(head_bytes(p))))   # tools02c (S2_TSE): kit-relative, as the shared gate reads it
    for p in getattr(a, '_hdrs', []):   # tools02d: the shared headers of a --headers build
        d = open(p, 'rb').read(); dst = os.path.join(out, 'stage', p); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(d)
        files.append((p, sha(d), str(d.count(b'\n') + (0 if d.endswith(b'\n') else 1)), 'stage/' + p, 'replace', sha(head_bytes(p))))
    W = lambda fn, hdr, rows: open(os.path.join(out, fn), 'w').write(hdr + ''.join('\t'.join(r) + '\n' for r in rows))
    W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', files)
    P_ = json.load(open(os.path.join(out, '_work', 'head_pairs.json')))['pairs']
    # (P2_VIL_4) an owner reached only by map-only HAND lines has no '#self' in head_pairs.json: its leaf is its unchanged self (self_symbols.tsv)
    sself = {q[0]: q[1] for q in (l.split('\t') for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]) if len(q) > 1}
    W('OWNERS.tsv', 'address\tleaf\n', [(o, selfs[o][1] if o in selfs else (P_.get(o + '#self') or sself.get(o, ''))) for o in ok])
    W('RENAME.tsv', 'old\tnew\taddress\tnote\n', [(x, p, o, ('the self' if s else ('the call / reference to 0x' + t.upper()) if t else 'a definition inside the object with no retail target (HAND, map only)') + ' (respell_batch)') for x, p, o, t, s in renames])
    W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [tuple(x) for x in leafeq])
    # tools02d: the self line keeps the row's HEAD grade (an objeq-equal respell does not change it; S2_HDRA's MATCH rows), else RELOCATION_MATCH
    hgrade = {q[0]: q[2] for q in (l.split('\t') for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]) if len(q) > 2 and q[2] in ('MATCH', 'RELOCATION_MATCH')}
    W('SELF_SYMBOLS.tsv', '', [(o, p, hgrade.get(o, 'RELOCATION_MATCH'), p) for o, (x, p) in selfs.items()])
    W('RENAMED.tsv', 'old_symbol\ttarget\n', [(x, o) for o, (x, p) in selfs.items()])
    # table: per (X, T) respelt
    done = collections.defaultdict(set)
    for x, p, o, t, s in renames:
        if x == p: continue   # (P2_VIL_4) an identity HAND line (old == new) respells nothing: no table delete for its binding
        if re.fullmatch(r'[0-9a-f]{8}', t or ''): done[(x, t)].add(o)
    tch, moves_pred = [], {}
    tabset = {(q[0], q[1]) for q in tab if len(q) > 1}
    for (x, t), os_ in sorted(done.items()):
        rem = sorted(B.get((x, t), set()) - os_ - ({t} if x == P_.get(t + '#self') else set()))
        if (x, t) in tabset:
            if not rem: tch.append(('delete', x, t, wit[(x, t)], 'respell_batch %s: every binder of this spelling is respelt (%s)' % (kid, ','.join(sorted(os_)))))
            elif wit[(x, t)] in os_: tch.append(('rewitness', x, t, rem[0], 'respell_batch %s: the witness is respelt; %d binders remain' % (kid, len(rem))))
    for x, p, o, t, s in renames:
        if not re.fullmatch(r'[0-9a-f]{8}', t or ''): continue   # tools02b (S2_04-1): a map-only rename has no retail target, so no table line
        if (p, t) not in tabset and not any(c[0] == 'add' and c[1] == p and c[2] == t for c in tch):
            tch.append(('add', p, t, o, 'respell_batch %s: the PDB spelling, bound by %s' % (kid, o)))
    tch, rok = residual_ok(tch, ent, files, P_, left, L, [(x, o) for o, (x, p) in selfs.items()])
    tch = definer_check(tch, ok, out)   # (N4_TOOLS1) a delete also needs no definer / referencer left, not only no census binder
    W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', tch)
    W('RESIDUAL_OK.tsv', 'symbol\treason\n', rok)
    # predicted moves: a target whose only remaining non-P spellings are all respelt everywhere reads agree_pdb (when P is a PDB name)
    for t in sorted({t for _, t in done}):
        r = base.get(t, {}); names = set(r.get('names') or []); P = next((l['P'] for l in L if l['target'] == t), '')
        gone = {x for (x, tt), os_ in done.items() if tt == t and not (B.get((x, t), set()) - os_ - ({t} if x == P_.get(t + '#self') else set()))
                and not (x == P_.get(t + '#self') and t not in selfs)   # tools02d (K07-7): the target's own self keeps x unless it is respelt here
                and ((x, t) not in tabset or any(c[0] == 'delete' and c[1] == x and c[2] == t for c in tch))}
        newp = {p for x, p, o, tt, s in renames if tt == t}
        P = P or (sorted(newp)[0] if len(newp) == 1 else '')
        after = (names - gone) | newp   # tools02b (S2_03-1 / S2_04-2): the respelt spelling is a spelling of the target after the kit
        if names and P and after == {P} and r.get('status') != 'agree_pdb' and (P in PDB_NAMES() or r.get('rtti') == P):
            moves_pred[t] = (r.get('status', '-'), 'agree_pdb')
        elif names and P and after == {P} and r.get('status') != 'agree_std' and P not in PDB_NAMES() and IS_STD(P):
            moves_pred[t] = (r.get('status', '-'), 'agree_std')   # tools02f (G05-2): an STL / compiler name no PDB set spells reads agree_std
    W('EXPECTED_MOVES.tsv', 'address\tfrom\tto\n', [(t, f, to) for t, (f, to) in sorted(moves_pred.items())])
    hah = []
    sys.path.insert(0, KT)
    import hdr_gate as HG
    cat = HG.catalog()
    for o in ok:
        p = 'rebuild/src/compiled/' + ent[o]['Source']; hb = head_bytes(p).decode('utf-8', 'replace')
        if HG.warnings(hb, p, HG.module_of(p, cat)): hah.append(o)
    open(os.path.join(out, 'HDR_AS_HEAD.txt'), 'w').write(''.join(o + '\n' for o in hah))
    defs = set()
    for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[0].lower() not in ok and any(q[1] == p for o, (x, p) in selfs.items()): defs.add(q[0].lower())
    open(os.path.join(out, 'OWNER_DEFINERS.txt'), 'w').write(''.join(d + '\n' for d in sorted(defs)))
    for fn in ('DEFINERS.txt', 'ROWS.txt', 'BOOK_EXTRA.txt'): open(os.path.join(out, fn), 'w').write('')
    open(os.path.join(out, 'rows.txt'), 'w').write(''.join(o + '\n' for o in ok))
    # (PLAN5 tools) OPTION_S.tsv: every proven owner that compiles another landed row's source through `#include "../src/compiled/..."`
    # (an Option S thin or fold row) gets its `thin parent` line, so the gate links one object per translation unit (agent C's replay of
    # P4B_R7FIX: the tool proved four thin rows but left their lines to a hand edit). Lines already in the file are kept.
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
    import naming_status as NS
    lent = NS.landed_rows(); im = NS.includers_map(lent); by_src = {}
    for ad, kv in lent.items(): by_src.setdefault(kv.get('Source', ''), []).append(ad)
    osl = set()
    for src, incs in im.items():
        for th in incs:
            if th.lower() in ok:
                par = sorted(by_src.get(src, []), key=lambda x: (x.lower() not in ok, x))
                if par: osl.add((th.lower(), par[0].lower()))
    op = os.path.join(out, 'OPTION_S.tsv')
    have = [l.split('\t')[:2] for l in open(op).read().splitlines()[1:] if l.strip()] if os.path.exists(op) else []
    allo = sorted({tuple(x) for x in have if len(x) == 2} | osl)
    if allo: open(op, 'w').write('thin\tparent\n' + ''.join('%s\t%s\n' % x for x in allo))
    print('OPTION_S lines: %d (%d found by the tool)' % (len(allo), len(osl)))
    for fn, h in (('BOUNDS.tsv', 'start\tlength\tname\tevidence\n'), ('CATALOG_EDITS.tsv', 'address\tfield\told\tnew\n'), ('DESCRIPTIVE.tsv', 'action\taddress\tsymbol\tbasis\tnote\n'),
                  ('GAPS.tsv', 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n'), ('LABELS.tsv', 'address\tname\tevidence\n'),
                  ('MANIFEST_RELABEL.tsv', 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'),
                  ('NEW_ROWS.tsv', 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'), ('OPTION_S.tsv', 'thin\tparent\n'),
                  ('ORACLE_EDITS.tsv', 'address\tfield\told\tnew\n'), ('RESIDUAL_OK.tsv', 'symbol\treason\n'), ('VT_ACCEPT.tsv', 'address\tverdict\n')):
        if not os.path.exists(os.path.join(out, fn)): open(os.path.join(out, fn), 'w').write(h)
    write_left(out, left)
    # the gate the kit lands under
    if a.local_gate:
        shutil.copy(os.path.join(KT, 'land_check.sh'), os.path.join(out, 'land_check.sh')); os.makedirs(os.path.join(out, 'tools'), exist_ok=True)
        for t in ('apply_new_rows.py', 'catalog_reindent.py', 'comdat_cmp.py', 'leafeq.py', 'lmap.py', 'hdr_gate.py', 'strongdef_check.py'): shutil.copy(os.path.join(KT, t), os.path.join(out, 'tools', t))
        shutil.copy(os.path.join(CO, 'objeq_rename.py'), os.path.join(out, 'tools', 'objeq_rename.py'))
    else: shutil.copy(os.path.join(KT, 'land_check.stub.sh'), os.path.join(out, 'land_check.sh'))
    # check the prediction with the tracker on the worktree, the kit's tables applied (then restored)
    chk = verify_moves(out, tch, selfs, moves_pred)
    n_l = sum(1 for _ in open(os.path.join(out, 'LEFT.tsv'))) - 1
    rd = os.path.join(out, 'README.md')
    if not os.path.exists(rd):
        open(rd, 'w').write('# Kit %s (respell_batch.py)\n\nRows proven: %d; lines left: %d (LEFT.tsv); predicted moves: %d; tracker check: %s.\n'
                            % (kid, len(ok), n_l, len(moves_pred), chk))
    print('build: %d rows proven, %d renames, %d leafeq, %d self respells, %d table lines, %d predicted moves (tracker check: %s), %d lines left'
          % (len(ok), len(renames), len(leafeq), len(selfs), len(tch), len(moves_pred), chk, n_l))

def definer_check(tch, ok, out):
    """(N4_TOOLS1, N3 S1_01: 0x0041DB84) The delete test above counts census binders: rows whose graded leaf relocates to (X, T). A row
    that only defines the spelling (a same-TU stand-in body that its own leaf does not call) is no binder, so a delete could leave a landed
    definer with no table home, and gate step 3d stopped on it (0x0041CFB2). Each delete is checked here with gate
    step 3d's own census (kit/orphan_check.py), run on the worktree as the build leaves it (the proven edits in place), with only the
    deletes applied to reloc_bindings.tsv and restored after. A delete whose symbol a landed row outside the kit still defines or references
    (not cleared by a nohome booking) is dropped: the line is rewitnessed to the lowest such row when its witness is a kit row, else kept.
    The respell itself stays; DEFINER_KEPT.tsv lists what was kept and why."""
    dels = [c for c in tch if c[0] == 'delete']
    if not dels: return tch
    NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
    wd = os.path.join(out, '_work', 'definer_check'); shutil.rmtree(wd, ignore_errors=True); os.makedirs(wd)
    p = 'rebuild/oracles/reloc_bindings.tsv'; keep = open(p, 'rb').read()
    hs, hb = os.path.join(wd, 'self_symbols_head.tsv'), os.path.join(wd, 'reloc_bindings_head.tsv')
    shutil.copy('rebuild/oracles/self_symbols.tsv', hs); open(hb, 'wb').write(keep)
    gone = {(NA(c[1]), c[2].lower()) for c in dels}
    try:
        Lb = keep.decode('utf-8', 'replace').split('\n')
        open(p, 'w', encoding='utf-8').write('\n'.join([Lb[0]] + [l for l in Lb[1:] if l and (NA(l.split('\t')[0]), l.split('\t')[1].lower() if '\t' in l else '') not in gone]) + '\n')
        r = sh(['python3', os.path.join(KT, 'orphan_check.py'), out, wd, hs, hb] + sorted(ok))
    finally:
        open(p, 'wb').write(keep)
    op = os.path.join(wd, 'ORPHANS.tsv')
    if not os.path.exists(op): sys.exit('definer_check: orphan_check.py wrote no ORPHANS.tsv: ' + (r.stdout + r.stderr)[-400:])
    orph = collections.defaultdict(list)
    for l in open(op).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 3 and not q[3].startswith('booked'): orph[q[0]].append((q[1], q[2], q[3]))
    new, kept = [], []
    for c in tch:
        if c[0] == 'delete' and NA(c[1]) in orph:
            rs = sorted(orph[NA(c[1])]); w = rs[0][0]
            kept.append((c[1], c[2], ','.join('%s:%s:%s' % x for x in rs)))
            if c[3].lower() in ok: new.append(('rewitness', c[1], c[2], w, 'respell_batch: 0x%s still %s this spelling (gate step 3d census, N4_TOOLS1); the line stays' % (w.upper(), rs[0][1])))
            continue
        new.append(c)
    with open(os.path.join(out, 'DEFINER_KEPT.tsv'), 'w') as f:
        f.write('symbol\ttarget\tlanded rows (row:use:verdict)\n'); [f.write('\t'.join(k) + '\n') for k in kept]
    print('definer_check: %d deletes, %d kept because a landed row outside the kit still defines or references the spelling' % (len(dels), len(kept)))
    return new

def residual_ok(tch, ent, files, P_, left, L, renamed=()):
    """land_check 3b greps `Class::member` of every deleted symbol in landed sources and tests outside the kit. A hit is answered (RESIDUAL_OK)
    only when its row's census pairs at HEAD prove it does not bind (X, T), or it is a test (tests are not landed objects); a hit in a row with no
    census entry, or one that binds (X, T), keeps the table line (the delete is dropped and its address stays unmoved)."""
    mine = {f[0] for f in files}; src2a = {'rebuild/src/compiled/' + kv['Source']: a for a, kv in ent.items()}
    keep, rok = [], []
    for c in list(tch) + [('renamed', x, tg) for x, tg in renamed]:
        if c[0] not in ('delete', 'renamed'): keep.append(c); continue
        x, tg = c[1], c[2]
        dm = sh(['llvm-undname', x]).stdout.strip().splitlines()
        m = (re.search(r'(\w+)::(~?\w+)\(', dm[-1]) or re.search(r'(\w+)::(\w+)$', dm[-1])) if dm else None
        pat = r'\b%s::%s\b' % (m.group(1), m.group(2)) if m else re.escape(x)
        hits = [h for h in sh(['grep', '-rlE', pat, 'rebuild/src/compiled', 'rebuild/tests']).stdout.split() if h not in mine]
        bad = [h for h in hits if h.startswith('rebuild/src/') and (src2a.get(h) is None or src2a[h] + '#self' not in P_ or (x, tg) in {tuple(q) for q in P_.get(src2a[h], [])})]
        if bad:
            for ln in L:
                if ln['X'] == x and ln['target'] == tg: left.append((ln, 'residual text hit with no census proof (%s): table line kept' % bad[0]))
            continue
        if c[0] == 'delete': keep.append(c)
        if hits:
            nr = sum(h.startswith('rebuild/src/') for h in hits)
            rok.append((x, 'respell_batch: the text census greps `%s::%s`, which also matches %d other landed rows and %d tests; the object census (census '
                        'cache pairs at HEAD) shows none of those rows binds this spelling at 0x%s' % (m.group(1) if m else '?', m.group(2) if m else '?', nr, len(hits) - nr, tg.upper())))
    return keep, rok

def verify_moves(out, tch, selfs, pred):
    W = os.path.join(out, '_work'); tf = os.path.join(W, 'tc.tsv')
    open(tf, 'w').write('action\tsymbol\ttarget\twitness\tnote\n' + ''.join('\t'.join(r) + '\n' for r in tch))
    keep = {p: open(p, 'rb').read() for p in ('rebuild/oracles/reloc_bindings.tsv', 'rebuild/oracles/self_symbols.tsv')}
    try:
        if tch:
            r = sh(['python3', os.path.join(LT, 'naming_batch/apply_table.py'), tf], env=dict(os.environ, FABLE_ROOT=ROOT))   # tools02h: the worktree's table
            if 'misses 0' not in r.stdout + r.stderr: return 'apply_table misses: ' + (r.stdout + r.stderr).strip()[-200:]
        if selfs:
            p = 'rebuild/oracles/self_symbols.tsv'; Lx = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
            hgrade = {q[0]: q[2] for q in (l.split('\t') for l in open(os.path.join(out, 'SELF_SYMBOLS.tsv'), encoding='utf-8').read().splitlines()) if len(q) > 2}   # the grade assemble wrote
            Lx = [('\t'.join([q.split('\t')[0], selfs[q.split('\t')[0]][1], hgrade.get(q.split('\t')[0], 'RELOCATION_MATCH'), selfs[q.split('\t')[0]][1]]) if q.split('\t')[0] in selfs else q) for q in Lx]
            open(p, 'w', encoding='utf-8').write('\n'.join(Lx) + '\n')
        sh(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', W + '/trk1', '--dump-rec', W + '/after.json'], check=True)
    finally:
        for p, b in keep.items(): open(p, 'wb').write(b)
    b, a2 = json.load(open(W + '/base.json')), json.load(open(W + '/after.json'))
    st = lambda r: (r or {}).get('status', '-')
    mv = {x: (st(b.get(x)), st(a2.get(x))) for x in set(b) | set(a2) if st(b.get(x)) != st(a2.get(x))}
    bad = [(x, 'tracker', '%s->%s' % v, 'predicted %s' % ('%s->%s' % pred[x] if x in pred else 'no move')) for x, v in sorted(mv.items()) if pred.get(x) != v]
    bad += [(x, 'predicted', '%s->%s' % v, 'tracker: no move') for x, v in sorted(pred.items()) if x not in mv]
    worse = [(x, 'worse', '%s->%s' % v, 'agree -> open') for x, v in sorted(mv.items()) if v[0].startswith('agree') and not v[1].startswith('agree')]
    with open(os.path.join(out, 'FINDINGS.tsv'), 'w') as f:
        f.write('address\tsource\tmove\tnote\n')
        for r in bad + worse: f.write('\t'.join(r) + '\n')
    return 'matches (%d moves)' % len(mv) if not bad and not worse else '%d mismatches, %d agree->open (FINDINGS.tsv)' % (len(bad), len(worse))

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('mode', choices=('prep', 'build')); ap.add_argument('kit'); ap.add_argument('out')
    ap.add_argument('--auto', action='store_true'); ap.add_argument('--hand', default=''); ap.add_argument('--kit-id', default='')
    ap.add_argument('--local-gate', action='store_true'); ap.add_argument('--headers', action='store_true'); ap.add_argument('--cache', default=os.path.join(S, 'census', 'cache'))
    a = ap.parse_args()
    if os.path.realpath(ROOT) == '/home/user/FableDecomp': sys.exit('run in a worktree, not the shared checkout')
    # tools02h (V01-2): env.sh exports FABLE_ROOT=/home/user/FableDecomp; every tool this one runs (cc.py's include path, apply_table,
    # pk_all, the tracker) must read and write the worktree, so FABLE_ROOT / W are this worktree for all of them
    if os.path.realpath(os.environ.get('FABLE_ROOT', ROOT)) != os.path.realpath(ROOT): print('respell_batch: FABLE_ROOT %s -> %s (the worktree)' % (os.environ.get('FABLE_ROOT'), ROOT))
    os.environ['FABLE_ROOT'] = os.environ['W'] = ROOT
    os.makedirs(a.out, exist_ok=True); OUTDIR[0] = a.out
    prep(a) if a.mode == 'prep' else build(a)

if __name__ == '__main__':
    main()
