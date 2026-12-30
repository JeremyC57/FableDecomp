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
  Rows that include a changed source (2026-12-24, first case 0x0122A790 under 0x01224100): a landed thin or fold row the kit does not
                                                     change itself, but whose file compiles a source the kit changes (`#include "../src/compiled/..."`), joins the kit. Each is
                                                     named on the screen, compiled with HEAD's text and with the kit's, and must prove its own function like any
                                                     owner. It gets its lines in rows.txt, OWNERS.tsv, LEAFEQ.tsv and OPTION_S.tsv; FILES.tsv only when its comment
                                                     lines change. EH funclet rows do not join this way.

KIT.tsv: a PLAN3 row-range / family kit file (columns address, family, kind, side, route, target_spelling, owner_rows, flags).
--decl DECL.tsv (owner 2026-12-18, EXTRA_RULES "strong local copies" rules 1 and 4): columns copy, symbol, home [, basis, home_not_self].
                                                     Each copy row's source turns its own copy of symbol into the shared declaration
                                                     (pipeline5/pl_decledit.py); the lines pl_decledit skipped (DECL.tsv.skipped) are dropped from the proof.
                                                     Checked here, per copy row (naming_batch/decl_check.py): the DECL.tsv text (read_tsv) and plan
                                                     (plan_refusals: the home is another row, not itself a planned copy of the symbol, and its census self is
                                                     the symbol or the line says why); the HEAD copy is strong (rule 1) or, with --pickany, COMDAT selection 2
                                                     against a strong home (rule 4); the new object no longer defines it; the rest of the object is equal
                                                     (rest_equal: only the copy, pick-any COMDATs only it used and file-static data only it read go); rule (a) leafeq of the `// Leaf:`; rule
                                                     (b) the home's HEAD object defines the symbol and the row + home link (no /FORCE:MULTIPLE) has no LNK2005
                                                     or unresolved error on it and gains no LNK2005 over HEAD (link_home); rule (c) the census reference calls
                                                     the home or the copy is comdat_cmp IDENTICAL; rule (d) no Option S row includes the source and no emitter
                                                     booking names it; pk_all gains no NEQ copy. No rename, no table line, no tracker move.
--gthin GTHIN.tsv (coordinator ruling 2026-12-18): columns grow, home. pipeline5/pl_gthin.py dropped the home model's stray `virtual ~C();` and
                                                     made the ??_G row an Option S thin row of the home (0x004FB310 form). Proof per pair: the home's leaf
                                                     leafeq-equal, the home object equal except its ??_G COMDAT (rest_equal changed=), the home's ??_G comdat_cmp
                                                     IDENTICAL to the grow row's HEAD copy, no shared header declares that destructor; the thin row's ??_G leaf
                                                     leafeq-equal; pk_all gains no NEQ on either. Home and thin row prove or revert together.
                                                     The kit's NOHOME_BOOK.tsv books each home's ??_G copy at the ??_G row's address (addr: shape).
--pickany: rule 4 (owner 2026-12-18): a pick-any copy against a strong home may also become a declaration (off by default).
--model MODEL.tsv (optional; class tables of the script classes, 2026-12-23): rows (first column) whose edit changes only what a local class
                                                     declares (the slots of its class table). Nothing is respelt in them, so there is no pair; the unchanged self
                                                     is proven like any other: objeq, or leafeq with the self as its own pair (LEAFEQ.tsv takes the line). A row
                                                     outside the file is reverted as before. The build does NOT judge the tables: vtgate2 / vtbetter do (gate step
                                                     6), so run them before the hand-over. The file may name rows this build does not change.
--pk-debt PKD.tsv (optional; coordinator ruling 2026-12-18, EXTRA_RULES "unreferenced pick-any debt copy", P3_CTS_1): lines `address symbol
emitter`. A pick-any NEQ copy the row's new object gains (step 5) is excused only when (a) nothing refers to it but its own `.debug$F` /
associative (selection 5) sections, (b) the emitter (a landed catalog row, possibly a row of this kit, compiled from its HEAD text) emits it
comdat_cmp IDENTICAL, and (c) the row's new source carries a `// Pick-any:` note naming the symbol. Each excused copy becomes a PK_DEBT.tsv
line (address symbol emitter; gate step 5 re-checks it) and a T3_ADD.tsv `pick-any debt (copy)` line; anything else still reverts the row.
--harmless DIR (optional; owner 2026-12-23, "harmless copies may stay"): a folder with DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt and README.md. A pick-any NEQ copy
the row's new object gains and no --pk-debt line excuses stays when coordinator/kit/harmless_copy.py finds every condition true (the same function gate step 5
calls; its head lists them). The files are copied into the kit, the `Cures tried for` lines into its README.md. Everything else reverts the row as before.
--hthin HTHIN.tsv (owner rule 3, 2026-12-18, the tested in-place form): columns home, parent, copy, symbol, edit [, new_leaf]. pipeline5/pl_hthin.py
                                                     marked each copy's own definition `inline` (or deleted it: edit decl) and made the home an Option
                                                     S thin row of the parent copy row (0x004FB310 form). Proof per home, all its rows together: each copy
                                                     row's leaf leafeq-equal, the rest of its object equal except the symbol (strong -> pick-any or gone),
                                                     no Option S includer or emitter booking, pk_all gains no NEQ; the parent's new object emits the symbol
                                                     pick-any and comdat_cmp IDENTICAL (selection aside) to the home's HEAD copy; the thin home's leaf
                                                     (compiled at the home's path with its flags) leafeq-equal to the HEAD home's, every other external the
                                                     HEAD home defined still defined by the thin object, no landed row includes the home, pk_all gains no NEQ;
                                                     the copy rows' new objects link (no /FORCE:MULTIPLE) with no LNK2005 or unresolved error on the symbol.
HAND.tsv (optional): extra map lines `owner old new target` for edits whose old spelling is not the census pair's (e.g. a renamed local class).
  With --hthin (F6): a HAND line whose owner is a thin home is a callee pair of that home (the HEAD home and the parent's copy name the
  callee differently); it joins the home's leaf map and is recorded like an ordinary respelt pair, with the closure check on its target.

Per edited row (build):
  1. header policy (kit/hdr_gate.py rules): a gained SHARED_HEADER_AVAILABLE / GENERIC_STRUCT warning reverts the row (no new row-local model
     where a shared header exists; PLAN3 route header_test_first lines that would need one go to the header queue);
  2. the HEAD text and the new text are compiled at the row's own path with its catalog flags (cc.py), the rename map is the kit's (X -> P)
     pairs whose X the HEAD object has and whose P the new object has, plus HAND lines, plus the compiler-local `$L` map (kit/lmap.py; the
     landing regenerates it, so RENAME.tsv carries none);
  3. proof: objeq_rename (whole object, 7c). For a self respell whose class model changes, the leaf COMDAT compare (leafeq, 7d) instead,
     with any number of callee pairs (one LEAFEQ.tsv line each; gate step 7d reads every line; N1_TOOLS5's two-pair cap lifted by the
     coordinator ruling 2026-12-18, P3 tools patch). The `$L` map keys each leaf by its full mangled symbol read through the row's rename
     map (kit/lmap.py MAP), so a self respell of a row with a jump table pairs its labels. A row that NUMBER_SYMBOL.tsv names (kit/number_symbol.py: a
     typed-in retail address becomes a named symbol; the file stands beside KIT.tsv) needs no pair and is always proven by leafeq, with --number-symbol; its
     missing table lines are added, its self line gets RELOCATION_MATCH, and a line whose row does not prove stops the build;
  4. second-target refusal (tools01 A3.4 semantics): an external, non-placeholder P already bound at another target reverts the row;
     an X the row binds at two targets reverts it (the rename would move both). (account B, 2026-12-22) The row's own self is not external when
     its new object defines P as a file static and holds no other symbol of that name: storage class 3 in the object's symbol table, since the
     decorated name of a file static is the external one's (static_self; the landing's own reading, reloc_identity.second_target). A callee
     pair keeps the refusal where P is an external reference; it passes when P is a file static of the row's own new object, too, and that body
     is the function of Fable.exe at the target, the one address X has in the row's HEAD object (static_callee, 2026-12-29);
  5. pk_all --leaf: a pick-any copy that differs from its home and is new in the row reverts it. One case is no debt (account B, 2026-12-23): pk_all
     reads the copy at an address that its name has only from lines this kit takes away. The copy is skipped when the row respells the name there
     or has no line for the name, every row that gives the name that address respells it in this kit, and nothing refers to the copy but its own
     .debug$F (retired_copy). The build stops when one of those rows does not prove or the table keeps the line (retired_open), and lists the copies in README.md;
A failed row is restored to HEAD (source and test) and each of its lines goes to LEFT.tsv with the reason.

Kit (OUT): FILES.tsv (+ stage/), OWNERS.tsv, RENAME.tsv, LEAFEQ.tsv, SELF_SYMBOLS.tsv / RENAMED.tsv (self respells), TABLE_CHANGES.tsv
(delete when no binder of (X, T) is left anywhere in the census and (N4_TOOLS1) gate step 3d's orphan census finds no landed definer or
referencer of X outside the kit (else the line stays, DEFINER_KEPT.tsv), rewitness when the table's witness was respelt and others remain, add (P, T)
when absent), HDR_AS_HEAD.txt (owners with header warnings at HEAD), OWNER_DEFINERS.txt (landed rows whose self is a new defined name),
EXPECTED_MOVES.tsv (predicted from the census, then checked by running the tracker on the worktree with the kit's tables applied; a
mismatch is written to FINDINGS.tsv, never copied over the prediction), LEFT.tsv, land_check.sh (the stub, or with --local-gate a copy of
coordinator/kit/land_check.sh plus tools/, for gating before tools02 is applied), README.md (skeleton). The worktree keeps the proven edits."""
import argparse, collections, csv, glob, hashlib, json, os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import census_pairs as CP   # noqa: E402

ROOT = os.getcwd(); S = os.environ.get('S', ''); OUTDIR = ['']
LT = os.path.join(ROOT, 'tools/decomp_pipeline/linux_lane/lane_tools'); CO = os.path.join(LT, 'coordinator'); KT = os.path.join(CO, 'kit')
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'coordinator', 'kit'))
import funclet_row as FR   # noqa: E402
import leafeq_site as LS   # noqa: E402
import number_symbol as NUM   # noqa: E402
import text_site as TSI   # noqa: E402
ACC = re.compile(r'^\?(\w+)@((?:\w+@)+)@([A-Z])([A-E]?)(.*)$')
LET = {'A': ('private', False), 'B': ('private', False), 'C': ('private', True), 'D': ('private', True), 'I': ('protected', False),
       'J': ('protected', False), 'K': ('protected', True), 'L': ('protected', True), 'Q': ('public', False), 'R': ('public', False),
       'S': ('public', True), 'T': ('public', True)}   # (access, static); U..Z / E / M (virtual) are not letters-only edits here
PER_TU = re.compile(r'^(_\$E\d+|\?\$S\d+@|.*\?A0x[0-9a-f]{8}@)')
def owner_definers(lines, ok, selfs):
    """landed rows outside the kit whose own name is a new own name of the kit (OWNER_DEFINERS.txt: step 7b links them beside the kit's rows).
    A `_$E<n>` is static in every object (C_ATEXIT_1, 2026-12-23): two of them cannot clash, and the 140 rows that share the few names only bring their units in twice."""
    new = {p for p in selfs if not per_file(p)}
    return {q[0].lower() for q in (l.split('\t') for l in lines) if len(q) > 1 and q[0].lower() not in ok and q[1] in new}

def per_file(p):
    """(account B, 2026-12-23; first case B_PRIMHANDLE_4) True for `_$E<n>`, the name VC7.1 numbers anew in each file: many functions have it, so an add line
    would give one name several addresses in reloc_bindings.tsv and the booking refuses the kit. The row's line in self_symbols.tsv is its record."""
    return re.fullmatch(r'_\$E\d+', p) is not None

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
            open(mf, 'w').write('old\tnew\n%s\t%s\n' % (X, P)); lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no, mf]).stdout
            open(mf, 'a').write(lm)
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

def _flagstrip(x):   # (PLAN4 tools) the gate's own flag reading: land_check drops /O2 /Oy /W3 anywhere; `none` and `(none)` are the landed spellings of no flags
    return ' '.join(t for t in x.split() if t not in ('/O2', '/Oy', '/W3', 'none', '(none)'))   # (P3) 72 landed rows spell no flags `(none)`

def normalize_comments(o, sp, kv, lns, P_):
    txt = open(sp, newline='').read(); orig = txt
    # an EH funclet row's `// EH ... funclet @` line must stay the first line (the tracker's RP-1 rule matches the file's start): there the
    # new lines go behind the leading comment block, for any other row on top as before
    top = lambda s: (re.match(r'(?://[^\n]*\n)+', s) or re.match('', s)).end() if re.match(r'// EH (?:unwind )?funclet @ 0x[0-9A-Fa-f]+\b', s) else 0
    selfm = [ln for ln in lns if ln.get('self') == 'y']
    want = selfm[0]['P'] if selfm else (P_.get(o + '#self') or '')
    m = re.search(r'^// Leaf:[ \t]*(\S*)[^\n]*$', txt, re.M)
    if want.startswith('?'):
        if not m: i = top(txt); txt = txt[:i] + '// Leaf: %s\n' % want + txt[i:]
        elif m.group(1) != want and (not m.group(1).startswith('?') or want.startswith(m.group(1)) or (selfm and m.group(1) == selfm[0].get('X'))):
            txt = txt[:m.start(1)] + want + txt[m.end(1):]   # a plain or cut-short Leaf, or (tools02c, S1_SW1) the full old self of a self respell
    cf = kv.get('CompilerFlags', ''); f = re.search(r'^// Flags:[ \t]*(.*?)[ \t]*$', txt, re.M)   # (N1_TOOLS2) one line: an empty `// Flags:` must not read the next comment line
    if _flagstrip(f.group(1) if f else '') != _flagstrip(cf):
        if f: return 'the source // Flags: line differs from the catalog CompilerFlags (%s v %s): hand' % (f.group(1), cf)
        m = re.search(r'^// Leaf:[^\n]*\n', txt, re.M); i = m.end() if m else top(txt)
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

def kit_sources(texts, changed, read=None):
    """the changed landed row sources a row's text includes (`#include "../src/compiled/..."`, through any number of them): an EH funclet or
    Option S row is another row's file, so its HEAD object needs HEAD's text of that file too (first case 0x012167D0 under 0x00C74360)"""
    read = read or (lambda p: open(p, 'rb').read() if os.path.exists(p) else b'')
    seen, todo, ch = set(), list(texts), set(changed)
    while todo:
        for q in re.findall(rb'^[ \t]*#[ \t]*include[ \t]*"[^"\n]*?(src/compiled/[^"\n]+)"', todo.pop() or b'', re.M):
            p = 'rebuild/' + q.decode('utf-8', 'replace')
            if p in seen: continue
            seen.add(p); todo += [read(p), head_bytes(p) or b'']
    return sorted(seen & ch)

def including_rows(changed, rows, ent, lent=None, text=None):
    """{row: [changed sources]} (2026-12-24, A's order): the landed thin and fold rows that are not in the kit, but whose file compiles a source the kit changes
    (naming_status.includers_of, transitive, the walk header_includers makes). An EH funclet row is not one: it is graded inside its parent's object."""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
    import naming_status as NS
    pre = 'rebuild/src/compiled/'; text = text or FR.row_text; srcs = [p for p in sorted(changed) if p.startswith(pre)]; out = {}
    if srcs:
        lent = lent or NS.landed_rows(); have = {str(x).lower() for x in rows}
        for p in srcs:
            for x in NS.includers_of(p[len(pre):], lent):
                if x.lower() in ent and x.lower() not in have: out.setdefault(x.lower(), []).append(p)
    return {x: ps for x, ps in sorted(out.items()) if not FR.is_funclet(text(x))}
def parentless(inc, src2a, ok):
    """the rows of including_rows() that have no changed source left: every row whose source they include went back, so their object is HEAD's again"""
    return sorted(x for x, ps in inc.items() if not any(src2a.get(p) in ok for p in ps))

AUTHOR_FILES = ('HOME_CHANGE.tsv', 'TO_STRONG.tsv', 'LEAFEQ_SITE.tsv', 'NUMBER_SYMBOL.tsv', 'TEXT_SITE.tsv')   # written by the kit author beside KIT.tsv: a stated selection change; one relocation of a funclet row; a typed-in address that becomes a symbol; a text constant that becomes a named variable
def funclet_kit(d, a, rows, leafeq):
    """the directory funclet_row.py and leafeq_eh.py read as the kit, before the kit is assembled: the rows of this build, the LEAFEQ.tsv lines proven so
    far (funclet rows come last, so their parents' lines are there), the OPTION_S.tsv lines assemble() will write, and the author's files (AUTHOR_FILES)"""
    os.makedirs(d, exist_ok=True); w = lambda f, h, ls: open(os.path.join(d, f), 'w').write(h + ''.join('\t'.join(l) + '\n' for l in ls))
    w('rows.txt', '', [(r,) for r in rows]); w('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', leafeq)
    w('OPTION_S.tsv', 'thin\tparent\n', [(r, p) for r, p in ((r, FR.address(FR.included(FR.row_text(r)))) for r in rows) if p] + FR.option_s(os.path.join(a.out, 'OPTION_S.tsv')))
    for f in AUTHOR_FILES:
        src = next((q for q in (os.path.join(x, f) for x in (os.path.dirname(os.path.abspath(a.kit)), a.out)) if os.path.exists(q)), '')
        if src: shutil.copy(src, d)
        elif os.path.exists(os.path.join(d, f)): os.remove(os.path.join(d, f))
    return d
def tables(d, pairs):
    """(HEAD's reloc_bindings.tsv, the same with pairs (name, address) of this build so far), written into d: the table after the kit as the gate reads the real one"""
    h, n = os.path.join(d, 'bind_head.tsv'), os.path.join(d, 'bind_new.tsv'); t = head_bytes('rebuild/oracles/reloc_bindings.tsv') or b''; open(h, 'wb').write(t)
    open(n, 'wb').write(t.rstrip(b'\n') + b'\n' + ''.join('%s\t%s\t-\n' % p for p in sorted(set(pairs))).encode()); return h, n
def class_table_option(d, row, obj, lines, after, selfs, head):
    """leafeq's --class-table option for a row that names a class table in NUMBER_SYMBOL.tsv: vtgate2 on the new object against the tables as the kit leaves them.
    vtgate2 reads the tables under $W, so it gets a folder d/w of links to this tree in which only reloc_bindings.tsv is the kit's (after); selfs: (address, name)"""
    if not any(x[3].startswith('??_7') for x in lines): return []
    w = os.path.join(d, 'w'); shutil.rmtree(w, ignore_errors=True); os.makedirs(w + '/rebuild/oracles'); r = os.path.realpath
    for p in [x for x in os.listdir(ROOT) if x not in ('rebuild', '.git')] + ['rebuild/' + x for x in os.listdir(ROOT + '/rebuild') if x != 'oracles'] + ['rebuild/oracles/' + x for x in os.listdir(ROOT + '/rebuild/oracles') if x != 'reloc_bindings.tsv']: os.symlink(r(os.path.join(ROOT, p)), os.path.join(w, p))
    shutil.copy(after, w + '/rebuild/oracles/reloc_bindings.tsv'); x = os.path.join(d, 'selfs.tsv'); open(x, 'w').write(''.join('%s\t%s\n' % s for s in selfs))
    p = os.path.join(d, 'vt_%s.txt' % row); e = dict(os.environ, W=w, VTG_EXTRA=x, VTG_HEAD_BINDINGS=r(head)); q = subprocess.run(['python3', os.path.join(CO, 'vtgate2.py'), obj], env=e, capture_output=True, text=True); open(p, 'w').write(q.stdout + q.stderr); return ['--class-table', p]
def number_adds(num, ok, tabset, tch):
    """the TABLE_CHANGES.tsv add lines for the symbols of NUMBER_SYMBOL.tsv (kit/number_symbol.py) that no table line and no change of this kit binds there yet,
    anonymous-namespace hashes aside. num: {row: its lines}; ok: the proven rows; tabset: (symbol, address) at HEAD"""
    have = {(NUM.N(x), t) for x, t in tabset} | {(NUM.N(c[1]), c[2]) for c in tch if c[0] == 'add'}; out = []
    for o in sorted(set(num) & set(ok)):
        for _, off, v, x in num[o]:
            if (x, v) not in have and not per_file(x): have.add((x, v)); out.append(('add', x, v, o, 'respell_batch: the address row %s held as a number at +0x%x' % (o, off)))
    return out
def site_options(d, o, pairs):
    """the --site options of a funclet row when LEAFEQ_SITE.tsv of the kit names it (kit/leafeq_site.py). pairs: (new name, address) of this build so far;
    the table after the kit is HEAD's with these, as the gate reads the real one. A pair without an address (a HAND line with target `-`) is no table line
    (C, 2026-12-25): as an empty address it counted as a second one of its name"""
    if not any(x[0] == o for x in LS.read(d)[0]): return []
    return ['--site', o, os.environ.get('FABLE_EXE', 'Fable.exe'), *tables(d, [x for x in pairs if x[1]])]
def funclet_plan(o, head, new, units, proven, sself, hsy, mp, parent_text, leafeq=()):
    """step 3 for an EH funclet row whose whole object differs: ((head leaf, new leaf), callee pairs, offset, '') for leafeq --eh, or (None, [], None, why).
    units, proven: funclet_row.unit_rows and leafeq_rows; hsy: the symbols of the row's HEAD object; mp: (X, P, line) of its respelt names; leafeq: the
    LEAFEQ.tsv lines so far, from which the parent's new name comes when the row has no line for it"""
    p, off, why = FR.key(head, new, units, proven)
    if why: return None, [], None, why
    hl = FR.leaf_of(o, p, sself, parent_text)
    if not any(y['name'] == hl and y['sec'] > 0 for y in hsy.values()): return None, [], None, 'the HEAD object does not define the parent 0x%s, %s' % (p, hl[:100] or 'which has no name')
    own = {x: w for x, w, _ in mp}; par = {l[1]: l[2] for l in leafeq if l[0] == p}
    return (hl, own.get(hl, par.get(hl, hl))), [(x, w) for x, w, _ in mp if x != hl], off, ''
def funclet_reason(lines):
    """what the builder says about a failed leafeq --eh: every name without a map line, else the first reason"""
    ls = [l for l in lines if l and not l.startswith('LEAFEQ')]; no = [l for l in ls if l.startswith('no map line gives ')]
    return '; '.join(no)[:900] or (ls or ['?'])[0][:160]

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

def kit_flags(kit):   # {address: HEAD's flags} for the CompilerFlags lines of CATALOG_EDITS.tsv beside the KIT.tsv; the catalog in the tree has the new flags already
    f = os.path.join(os.path.dirname(os.path.abspath(kit)), 'CATALOG_EDITS.tsv')
    return {q[0]: '' if q[2] == '-' else q[2] for q in (l.rstrip('\n').split('\t') for l in open(f, encoding='utf-8')) if len(q) > 3 and q[1] == 'CompilerFlags'} if os.path.exists(f) else {}
def kit_offsets(kit):   # {(address, old, new): (hex offset,)} of OFFSETS.tsv beside the KIT.tsv: the sixth LEAFEQ column (one old constant that becomes two)
    f = os.path.join(os.path.dirname(os.path.abspath(kit)), 'OFFSETS.tsv')
    return {tuple(q[:3]): (q[3],) for q in (l.rstrip('\n').split('\t') for l in open(f, encoding='utf-8')) if len(q) > 3} if os.path.exists(f) else {}
def leaf_line(text):   # the name of the source's `// Leaf:` line, or ''
    m = re.search(r'^// Leaf:[ \t]*(\S+)', text, re.M); return m[1] if m else ''
def head_leaf(o, P_, text, mp):   # HEAD's leaf of the row: its self; a funclet row may have no self line, then the Leaf line of the new source, taken back to the old name
    n = P_.get(o + '#self'); lf = leaf_line(text)
    return n or {p: x for x, p, _ in mp}.get(lf, lf)
def build(a):
    HEADFL, OFFS = kit_flags(a.kit), kit_offsets(a.kit)
    W = os.path.join(a.out, '_work'); ent = CP.catalog(ROOT)
    hp = json.load(open(W + '/head_pairs.json')); P_ = hp['pairs']; P_ = {k: ([tuple(x) for x in v] if isinstance(v, list) else v) for k, v in P_.items()}
    B = CP.binders(P_); base = json.load(open(W + '/base.json'))
    L = [dict(zip(['owner', 'target', 'X', 'P', 'kind', 'route', 'side', 'self', 'flags'], l.rstrip('\n').split('\t'))) for l in open(W + '/LINES.tsv').read().splitlines()[1:]]
    hand = collections.defaultdict(list)
    if a.hand:
        for r in csv.DictReader(open(a.hand), delimiter='\t'): hand[r['owner'].lower()].append((r['old'], r['new'], r['target'].lower()))
    import decl_check as DC
    decl = collections.defaultdict(set); a._decl = []; decl_skip = []; a._dapplied = set(); a._dnote = {}; a._dkind = {}; a._gthin = []; a._gcmp = {}; a._gleaf = {}
    decl_home = {}; decl_inc = {}; decl_emit = set(); decl_cmp = {}; decl_call = {}; a._dcmp = decl_cmp; a._dcall = decl_call
    gth = {}; gth_home = collections.defaultdict(list); decl_refused = {}
    a._pkdebt = []; a._pkwhy = {}; PKD = {}; a._vac = []; a._retc = []
    if a.pk_debt:
        rows_, err = read_pkd(a.pk_debt)
        if err: sys.exit('--pk-debt: ' + err)
        PKD = {(r[0], r[1]): r[2] for r in rows_}
    a._harm = []; HARM = None; harm_order = None
    if a.harmless:   # (owner 2026-12-23) reviewed copies that do the same as their home: one rule for this build and gate step 5
        sys.path.insert(0, KT); import harmless_copy as HARM
        if not HARM.refs(a.harmless): sys.exit('--harmless: no DIFFCOPY_REF.tsv with the header home, row, symbol, reason and a line in ' + a.harmless)
        harm_order = HARM.Order(ROOT)
    hth = collections.defaultdict(list); hcopy = collections.defaultdict(list); a._hthin = []; a._hcmp = {}; hfail = {}; a._hdebt = {}; a._hdep = {}
    if getattr(a, 'hthin', ''):   # owner rule 3 in-place form: the homes pl_hthin.py made thin rows of a copy row
        hrs, err = DC.read_tsv(a.hthin, ('home', 'parent', 'copy', 'symbol', 'edit'))
        if err: sys.exit('--hthin: ' + err)
        sk = set()
        if os.path.exists(a.hthin + '.skipped'):
            for l in open(a.hthin + '.skipped').read().splitlines():
                q = l.split('\t')
                if len(q) >= 3: sk.add(q[0].lower()); decl_skip.append((dict(owner=q[0].lower(), target=q[1].lower(), X='-', P='-'), 'hthin: not edited: ' + q[2]))
        for r in hrs:
            h = r['home'].lower()
            if h in sk: continue
            hth[h].append(r); hcopy[r['copy'].lower()].append(r); a._hthin.append(r)
    if a.gthin:   # the ??_G thin-row pairs pl_gthin.py applied
        grows, err = DC.read_tsv(a.gthin, ('grow', 'home'))
        if err: sys.exit('--gthin: ' + err)
        sk = set()
        if os.path.exists(a.gthin + '.skipped'):
            for l in open(a.gthin + '.skipped').read().splitlines():
                q = l.split('\t')
                if len(q) >= 3: sk.add(q[0].lower()); decl_skip.append((dict(owner=q[0].lower(), target=q[1].lower(), X='-', P='-'), 'gthin: not edited: ' + q[2]))
        for r in grows:
            g, h = r['grow'].lower(), r['home'].lower()
            if g in sk: continue
            gth[g] = h; gth_home[h].append(g); a._gthin.append(r)
    if a.decl:
        rws, err = DC.read_tsv(a.decl, ('copy', 'symbol', 'home'))
        if err: sys.exit('--decl: ' + err)
        a._decl = rws
        refuse, a._dnote = DC.plan_refusals(rws, lambda h: P_.get(h + '#self'))
        a._dapplied = DC.applied(rws, a.decl + '.skipped')
        for r in rws:
            k = (r['copy'].lower(), r['symbol'])
            if k not in a._dapplied: continue   # pl_decledit skipped it: LEFT.tsv has the reason, the row's other copies still prove
            if k in refuse: decl_skip.append((dict(owner=k[0], target=r['home'].lower(), X=k[1], P='-'), 'decl plan: ' + refuse[k])); continue
            decl[k[0]].add(r['symbol']); decl_home[k] = r['home'].lower()
        for k in refuse:   # a refused line refuses its whole row: the edited source carries that copy's edit too
            if k in a._dapplied: decl_refused.setdefault(k[0], 'decl plan: %s (%s)' % (refuse[k], k[1][:60])); decl.pop(k[0], None)
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline')); import naming_status as NS
        lr = NS.landed_rows()
        for c in decl:
            if c in ent:
                inc = NS.includers_of(ent[c]['Source'], lr)
                if inc: decl_inc[c] = {str(x) for x in inc}
        nh = 'rebuild/oracles/nohome_copies.tsv'
        if os.path.exists(nh): decl_emit = {e for l in re.findall(r'emitter:([0-9a-f,]+)', open(nh).read()) for e in l.split(',')}
        sk = a.decl + '.skipped'
        if os.path.exists(sk):   # pl_decledit.py's skipped lines
            for l in open(sk).read().splitlines():
                q = l.split('\t')
                if len(q) >= 3: decl_skip.append((dict(owner=q[0], target='-', X=q[1], P='-'), 'decl: not edited: ' + q[2]))
    plan_rows = {r['copy'].lower() for r in a._decl} | {r['home'].lower() for r in a._decl} | set(gth) | set(gth_home) | set(hth) | set(hcopy)
    miss = {str(x).lower() for x in hp.get('miss', [])}
    if plan_rows and plan_rows <= miss:   # an empty or wrong census cache: every check would read 'no census self'
        sys.exit('--decl / --gthin: the census cache has no entry for any planned row (FABLE_CENSUS_CACHE must name the populated cache)')
    src2a = {'rebuild/src/compiled/' + kv['Source']: ad for ad, kv in ent.items()}; tst2a = {'rebuild/tests/' + kv.get('TestSource', '-'): ad for ad, kv in ent.items()}
    changed = [l[3:] for l in git('status', '--porcelain', '--', 'rebuild/src/compiled', 'rebuild/tests').splitlines() if l[:2].strip() == 'M']
    rows = sorted({src2a[p] for p in changed if p in src2a} | {tst2a[p] for p in changed if p in tst2a})
    hdrs = [l[3:] for l in git('status', '--porcelain', '--', 'rebuild/include').splitlines() if l[:2].strip() == 'M']
    if hdrs and not a.headers: sys.exit('the worktree changes shared headers (%s): build them with --headers' % ' '.join(hdrs[:3]))
    other = [p for p in git('status', '--porcelain', '--', 'rebuild').splitlines() if p[3:] not in changed and p[3:] not in hdrs and not p[3:].startswith('rebuild/candidates/')]
    if other: sys.exit('build handles in-place respells of landed rows (and, with --headers, shared headers) only; other changes: %s' % ' '.join(x[3:] for x in other[:5]))
    eqd = header_includers(W, hdrs) if hdrs else set()   # tools02d: the rows a changed header reaches (their preprocessed text differs)
    inc_ = including_rows(changed, set(rows) | eqd, ent)
    for x, ps in inc_.items(): print('%s joins the kit: its file includes %s, which the kit changes' % (x, ', '.join(os.path.basename(p) for p in ps)))
    fun_ = {x for x in set(rows) | (eqd & set(ent)) if x in ent and FR.is_funclet(FR.row_text(x))}
    rows = sorted(set(rows) | (eqd & set(ent)), key=lambda x: (x in fun_, x not in gth_home, x in hth, x)); a._hdrs = hdrs; hard = []   # --gthin: homes first; --hthin: homes after their copies; EH funclet rows last, after their parents
    n_ = sum(x not in fun_ for x in rows); rows[n_:n_] = sorted(inc_)   # after the rows whose source they include, before the EH funclet rows
    nol = leafless(rows, P_, self_lines(), ent)
    if nol: sys.exit(NO_LEAF % (len(nol), ' '.join(nol)))
    ssl_ = self_lines(); pl_ = planned(rows, L, hand, P_, ssl_, ent, fun_); stop_stale(rows, pl_[0], pl_[1], ent)
    nd = next((x for x in (os.path.dirname(os.path.abspath(a.kit)), a.out) if os.path.exists(os.path.join(x, NUM.FILE))), ''); nlines, err = NUM.read(nd) if nd else ([], [])
    num = {x[0]: [y for y in nlines if y[0] == x[0]] for x in nlines}; a._num = num
    td = next((x for x in (os.path.dirname(os.path.abspath(a.kit)), a.out) if os.path.exists(os.path.join(x, TSI.FILE))), ''); tl, terr = TSI.read(td) if td else ([], []); tsi = {x[0] for x in tl}
    if terr or tsi - set(rows): sys.exit(terr[0] if terr else '%s names rows this build does not change: %s' % (TSI.FILE, ' '.join(sorted(tsi - set(rows)))))
    model, merr = read_model(a.model) if a.model else (set(), '')
    if merr: sys.exit('--model: ' + merr)
    model |= set(inc_)   # the kit respells nothing in them: the unchanged self needs no pair
    if err or set(num) - set(rows): sys.exit(err[0] if err else '%s names rows this build does not change: %s' % (NUM.FILE, ' '.join(sorted(set(num) - set(rows)))))
    tab = [l.split('\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
    tgt_of = collections.defaultdict(set); wit = {}
    for q in tab:
        if len(q) > 2: tgt_of[q[0]].add(q[1]); wit[(q[0], q[1])] = q[2]
    sys.path.insert(0, KT); sys.path.insert(0, CO)
    import hdr_gate as HG
    cat = HG.catalog()
    O = os.path.join(W, 'obj'); os.makedirs(O, exist_ok=True)
    left, ok, renames, leafeq, selfs = [], [], [], [], {}
    HDRC = {}; HDRT = {}; HDRS = []
    hinc = {}; hemit = set()
    if hth:
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline')); import naming_status as NS
        lr_ = NS.landed_rows()
        for c in set(hcopy) | set(hth):
            if c in ent:
                inc = [str(x).lower() for x in NS.includers_of(ent[c]['Source'], lr_) if str(x).lower() != c   # read on the edited tree: the kit's own thin homes aside
                       and not (str(x).lower() in hth and hth[str(x).lower()][0]['parent'].lower() == c)]
                if inc: hinc[c] = sorted(inc)
        nh = 'rebuild/oracles/nohome_copies.tsv'
        if os.path.exists(nh): hemit = {e for l in re.findall(r'emitter:([0-9a-f,]+)', open(nh).read()) for e in l.split(',')}
        a._hpar = {h: rs[0]['parent'].lower() for h, rs in hth.items()}
    if gth:
        import glob as _glob
        HDRS = sorted(_glob.glob('rebuild/include/**/*.h', recursive=True) + _glob.glob('rebuild/include/**/*.hpp', recursive=True))
    for o in rows:
        kv = ent[o]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv.get('TestSource', '-')
        lns = [l for l in L if l['owner'] == o and l['X'] != '-']
        def revert(why):
            for p in (sp, tp):
                if p in changed or o in inc_ and os.path.exists(p): subprocess.run(['git', 'checkout', '-q', '--', p])
            for ln in lns or [dict(owner=o, target='-', X='-', P='-')]: left.append((ln, why))
            if o in eqd: hard.append((o, why))   # tools02d: the header still reaches this row
        if o in inc_ and parentless({o: inc_[o]}, src2a, ok): print('%s leaves the kit again: no source it includes changes any more' % o); continue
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
            new_ = sorted(HG.warnings(nt, p, HG.module_of(p, cat)) - HG.warnings(hb, p, HG.module_of(p, cat)))
            if p == tp:   # a note for a test, as in the gate (kit/hdr_gate.py: the verifier's policy covers row sources, tests model fixtures)
                for g_ in new_: print('test note: %s: %s' % (o, g_))
                continue
            gained += new_
        # owner cleanup exception (EXTRA_RULES 2026-12-21, generator rows; hdr_gate.cleanup_exception, one implementation with the gate): a
        # gained SHARED_HEADER_AVAILABLE for a class the kit's LOCAL_MODEL_CLEANUP.tsv lists for this address is allowed and printed
        _hm = HG.cleanup_pairs(os.path.dirname(os.path.abspath(a.kit)), a.out)
        for g_ in [g for g in gained if HG.cleanup_exception(g, o, _hm)]:
            print('owner cleanup exception: %s: %s' % (o, g_)); gained.remove(g_)
        if gained: revert('header policy: gains ' + '; '.join(gained)); continue
        # 2. compile HEAD and new at the row's path
        new_txt = open(sp, 'rb').read(); h_txt = head_bytes(sp); ho, no = O + '/%s.head.obj' % o, O + '/%s.new.obj' % o
        hinc_ = [p for p in kit_sources((h_txt, new_txt), changed) if p != sp]   # (B, 2026-12-22) and HEAD's text of the kit's own sources it includes
        hnew = {h: open(h, 'rb').read() for h in list(hdrs) + hinc_}
        open(sp, 'wb').write(h_txt)
        try:
            for h in hnew: open(h, 'wb').write(head_bytes(h))   # tools02d: the HEAD object sees HEAD's headers
            okh = cc(sp, ho, dict(kv, CompilerFlags=HEADFL[o]) if o in HEADFL else kv)   # the HEAD object keeps the flags HEAD's catalog has
        finally:
            for h in hnew: open(h, 'wb').write(hnew[h])
        open(sp, 'wb').write(new_txt)
        if not okh: revert('HEAD text does not compile'); continue
        if not cc(sp, no, kv): revert('new text does not compile'); continue
        hs, hsy = objsyms(ho); ns, nsy = objsyms(no)
        if o in decl_refused: revert(decl_refused[o]); continue
        def hdr_decl(c_):   # shared headers that declare ~c_( (pl_gthin.header_declares; cached per class)
            if c_ not in HDRC:
                pat = re.compile(r'~\s*%s\s*\(' % re.escape(c_))
                HDRC[c_] = [h_ for h_ in HDRS if pat.search(HDRT.setdefault(h_, open(h_, errors='replace').read()))]
            return HDRC[c_]
        pk = os.path.join(LT, 'pk_all/pk_all.py')
        def neq_of(obj, row, leaf, strict=True):   # pk_all --leaf NEQ copies, or None when pk_all fails (rc must be 0, the TSV non-empty, and the leaf in the object)
            r_ = sh(['python3', '-I', '-B', pk, obj, row, '--leaf=' + leaf, '--tsv'])
            if r_.returncode != 0 or not r_.stdout.strip() or (strict and not leaf_named(r_.stdout, leaf)): return None
            return {(q[2], q[-1]) for q in (l.split('\t') for l in r_.stdout.splitlines()) if q and q[0] in ('NEQ', 'NEQ_AMBIG') and len(q) > 2}
        def head_obj(row, tag):   # the row's HEAD object (its HEAD text compiled at its own path; the worktree text restored)
            ob = O + '/%s.%s.obj' % (row, tag)
            if os.path.exists(ob): return ob
            sp_ = 'rebuild/src/compiled/' + ent[row]['Source']; cur = open(sp_, 'rb').read(); open(sp_, 'wb').write(head_bytes(sp_))
            try: okc = cc(sp_, ob, ent[row])
            finally: open(sp_, 'wb').write(cur)
            return ob if okc else None
        if o in decl:   # --decl: the copy row only stops defining its copy (rules (a) to (d) and rule 4, checked here; decl_check.py)
            hl = P_.get(o + '#self') or ''
            if not hl: revert('decl: no census self (leaf) for the row'); continue
            if o in decl_inc: revert('decl rule (d): an Option S row includes this source (%s)' % ','.join(sorted(decl_inc[o])[:3])); continue
            if o in decl_emit: revert('decl rule (d): nohome_copies books emitter:%s' % o); continue
            why = ''; hobs = {}
            for x in sorted(decl[o]):
                hm = decl_home[(o, x)]
                if hm not in ent: why = 'decl: home %s is not a landed row' % hm; break
                if hm in gth: why = 'decl: home %s becomes a thin row in this kit' % hm; break
                hob = head_obj(hm, 'home')
                if not hob: why = 'decl: home %s does not compile at HEAD' % hm; break
                hobs[x] = hob; hst = DC.strength(hob, x)
                if hst == 'undefined': why = 'decl rule (b): home %s does not define %s' % (hm, x[:70]); break
                hd_ = DC.definition(ho, x); pol = DC.copy_policy(hd_, hst, a.pickany)
                if pol: why = 'decl: %s: %s' % (x[:70], pol); break
                a._dkind[(o, x)] = 'strong' if (not hd_['comdat'] or hd_['sel'] == 1) else 'pickany'
                if DC.strength(no, x) != 'undefined': why = 'decl: new object still defines %s' % x[:80]; break
            if why: revert(why); continue
            okr, why = DC.rest_equal(ho, no, decl[o])
            if not okr: revert('decl: object differs beyond the deleted copies: ' + why); continue
            lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no]).stdout; lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + lm)
            r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), '--retail-addr', o, ho, no, hl, hl, lf])
            if r2.returncode != 0: revert('decl rule (a): leafeq fails: ' + (r2.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
            for x in sorted(decl[o]):   # rules (b) and (c) against the home's HEAD object
                hm = decl_home[(o, x)]; hob = hobs[x]
                okl, w2 = DC.link_home(DC.lnk_dir(O, '%s_%s' % (o, hm), x), no, hob, [x], ho)
                if not okl: why = 'decl rule (b): ' + w2; break
                cmp_ = sh(['python3', os.path.join(KT, 'comdat_cmp.py'), x, ho, hob, '--norm-anon'])
                open(O + '/comdat_%s_%s.txt' % (o, hm), 'a').write(cmp_.stdout); decl_cmp[(o, x)] = 'IDENTICAL' if cmp_.returncode == 0 else 'DIFFERENT'
                # rule 4: a pick-any copy (selection 2) against a strong home (selection 1) differs in the selection by definition; rule (c)
                # then reads comdat_cmp with the selection aside (size, value, bytes and relocations all 'same'), as the --hthin parent check does
                selaside = (cmp_.returncode != 0 and a._dkind.get((o, x)) == 'pickany' and DC.same_but_selection(cmp_.stdout))
                if selaside: decl_cmp[(o, x)] = 'IDENTICAL_BUT_SELECTION'
                calls = any(s_ == x and tt == hm for s_, tt in P_.get(o, []))
                decl_call[(o, x)] = calls
                if not calls and cmp_.returncode != 0 and not selaside: why = 'decl rule (c): the census reference does not call home %s and the copy is not comdat_cmp IDENTICAL' % hm; break
            if why: revert(why); continue
            hn, nn = neq_of(ho, o, hl), neq_of(no, o, hl)
            if hn is None or nn is None: revert('decl: pk_all failed on the %s object' % ('HEAD' if hn is None else 'new')); continue
            g = sorted(nn - hn)
            if g: revert('decl: pk_all: NEQ pick-any copy %s @ %s is new in this TU' % (g[0][1][:70], g[0][0])); continue
            ok.append(o); leafeq.append((o, hl, hl)); continue
        if o in hcopy and o not in hth:   # --hthin: a copy row (its copy strong -> pick-any or gone; the parent emits it)
            hl = P_.get(o + '#self') or ''
            if not hl: revert('hthin: no census self (leaf) for the copy row'); continue
            if o in hinc: revert('hthin: an Option S row includes this copy row (%s)' % ','.join(hinc[o][:3])); continue
            if o in hemit: revert('hthin: nohome_copies books emitter:%s' % o); continue
            why = ''; gone = []; chg = []
            for r in hcopy[o]:
                x = r['symbol']; k = r['edit'].strip().lower(); hst = DC.strength(ho, x); nst = DC.strength(no, x); par = r['parent'].lower() == o
                if hst == 'undefined': why = 'hthin: HEAD does not define %s' % x[:70]; break
                if k in ('inline', 'decl') and hst != 'strong': why = 'hthin: HEAD copy of %s is %s, not strong (edit %s)' % (x[:60], hst, k); break
                if k == 'none' and hst != 'pickany': why = 'hthin: HEAD copy of %s is %s (edit none needs pick-any)' % (x[:60], hst); break
                if k == 'decl' and nst != 'undefined': why = 'hthin: the new object still defines %s (edit decl)' % x[:60]; break
                if nst == 'strong': why = 'hthin: the new object still defines %s strong' % x[:60]; break
                if par and nst != 'pickany': why = 'hthin: the parent no longer emits %s (%s)' % (x[:60], nst); break
                (gone if nst == 'undefined' else chg).append(x)
            if why: revert(why); continue
            okr, why = DC.rest_equal(ho, no, gone, changed=chg)
            if not okr: revert('hthin: object differs beyond the copy: ' + why); continue
            lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no]).stdout; lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + lm)
            r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), '--retail-addr', o, ho, no, hl, hl, lf])
            if r2.returncode != 0: revert('hthin: copy row leafeq fails: ' + (r2.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
            for r in hcopy[o]:   # the parent's pick-any copy against the home's HEAD copy
                if r['parent'].lower() != o or (r.get('new_leaf') or '').strip(): continue
                hob = head_obj(r['home'].lower(), 'hhome')
                if not hob: why = 'hthin: home %s does not compile at HEAD' % r['home']; break
                c_ = sh(['python3', os.path.join(KT, 'comdat_cmp.py'), r['symbol'], no, hob, '--norm-anon'])
                open(O + '/comdat_h_%s_%s.txt' % (r['home'].lower(), o), 'w').write(c_.stdout)
                same = c_.stdout.rstrip().endswith('IDENTICAL') or all(l.split('\t')[-1] == 'same' for l in c_.stdout.splitlines()
                                                                         if l and not l.startswith(' ') and '\t' in l and not l.startswith('selection'))
                a._hcmp[r['home'].lower()] = 'IDENTICAL' if c_.returncode == 0 else ('IDENTICAL_BUT_SELECTION' if same else 'DIFFERENT')
                if not same: why = 'hthin: the parent copy of %s is not comdat_cmp IDENTICAL to home %s HEAD copy' % (r['symbol'][:60], r['home']); break
            if why: revert(why); continue
            hn, nn = neq_of(ho, o, hl), neq_of(no, o, hl)
            if hn is None or nn is None: revert('hthin: pk_all failed on the copy row'); continue
            if nn - hn: revert('hthin: pk_all: NEQ pick-any copy %s new in the copy row TU' % sorted(nn - hn)[0][1][:70]); continue
            ok.append(o); leafeq.append((o, hl, hl)); continue
        if o in hth:   # --hthin: the home, now an Option S thin row of its parent copy row
            rs = hth[o]; par = rs[0]['parent'].lower(); hl = P_.get(o + '#self') or ''; nl = (rs[0].get('new_leaf') or '').strip() or hl
            cobj = {}; why = ''
            for r in rs:   # a copy row the kit leaves unchanged (every line of it edit none: an in-class / inline body) is read from its HEAD object
                c = r['copy'].lower()
                if c in ok: cobj[c] = O + '/%s.new.obj' % c; continue
                if c in rows or any(x['edit'].strip().lower() != 'none' for x in hcopy[c]): why = 'hthin: copy row %s did not prove' % c; break
                cho = head_obj(c, 'hcopy')
                if not cho: why = 'hthin: copy row %s does not compile at HEAD' % c; break
                if DC.strength(cho, r['symbol']) != 'pickany': why = 'hthin: copy row %s (edit none) does not emit %s pick-any' % (c, r['symbol'][:60]); break
                if c in hinc and c != par: why = 'hthin: an Option S row includes copy row %s' % c; break
                if c == par and not (r.get('new_leaf') or '').strip():
                    c_ = sh(['python3', os.path.join(KT, 'comdat_cmp.py'), r['symbol'], cho, ho, '--norm-anon']); open(O + '/comdat_h_%s_%s.txt' % (o, c), 'w').write(c_.stdout)
                    same = c_.stdout.rstrip().endswith('IDENTICAL') or all(l.split('\t')[-1] == 'same' for l in c_.stdout.splitlines()
                                                                             if l and not l.startswith(' ') and '\t' in l and not l.startswith('selection'))
                    a._hcmp[o] = 'IDENTICAL' if c_.returncode == 0 else ('IDENTICAL_BUT_SELECTION' if same else 'DIFFERENT')
                    if not same: why = 'hthin: the parent copy is not comdat_cmp IDENTICAL to the HEAD home copy'; break
                cobj[c] = cho
            if why: revert(why); continue
            if not hl: revert('hthin: no census self (leaf) for the home'); continue
            if o in hinc: revert('hthin: a landed row includes the home (%s)' % ','.join(hinc[o][:3])); continue
            if par in hinc: revert('hthin: the parent %s already has an Option S includer (%s)' % (par, ','.join(hinc[par][:3]))); continue
            if par in hemit or o in hemit: revert('hthin: nohome_copies books an emitter: line on the home or parent'); continue
            tt_ = open(sp, encoding='utf-8', errors='replace').read()
            if [l for l in tt_.splitlines() if l.strip() and not l.startswith('//')] != ['#include "../src/compiled/%s"' % ent[par]['Source']]:
                revert('hthin: the home source is not the thin form (comments plus the one include of the parent)'); continue
            # (F6, AUTO1 PLAN 2026-12-21) callee HAND pairs of a thin home: the HEAD home names a callee by one spelling and the parent's copy by
            # another. Each pair goes into the home's leaf map and is recorded as the ordinary respell path records it (RENAME / LEAFEQ lines,
            # table changes), under that path's refusals (an X bound at two targets, a second target of P) plus: both names must be in the
            # objects, an address target must be the census target of X in this row, and (F2, the closure check) the target may not gain a
            # spelling: P is one of its census spellings already, or its new self in this kit (then it must prove too), or X leaves it
            # with this row (no other row binds X there and X is not its self).
            hcal = []; bad = ''
            for old, new, t in hand.get(o, []):
                if old == hl or old == new or (old, new) in {(x_, p_) for x_, p_, _ in hcal}: continue   # the self pair is the HTHIN line's new_leaf
                if old not in hs or new not in ns: bad = 'hthin: HAND pair %s -> %s: the HEAD home object lacks the old name or the thin object the new one' % (old[:50], new[:50]); break
                xt = {t_ for s_, t_ in P_.get(o, []) if s_ == old}
                if len(xt) > 1: bad = '%s is bound at %d targets in this row (the rename would move all)' % (old[:60], len(xt)); break
                if not re.fullmatch(r'[0-9a-f]{8}', t or ''):
                    if not xt: hcal.append((old, new, '')); continue   # map only: a definition inside the object with no retail target
                    t = next(iter(xt))   # the line gave no address but the census binds the old name in this row: that target, with every check below
                if xt and t not in xt: bad = 'hthin: HAND pair %s: target %s is not the census target (%s) of the old name in this row' % (old[:50], t, ','.join(sorted(xt))); break
                far = tgt_of.get(new, set()) - {t}
                if far and not PER_TU.match(new) and not standin(new): bad = 'second target: %s is already bound at %s' % (new[:60], ','.join(sorted(far)[:3])); break
                tself = P_.get(t + '#self') or ''; tsp = {s_ for (s_, t_) in B if t_ == t} | ({tself} if tself else set())
                tnew = ((hth[t][0].get('new_leaf') or '').strip() if t in hth else '') or next((l_['P'] for l_ in L if l_['owner'] == t and l_.get('self') == 'y'), '')
                if new in tsp: pass
                elif tnew and tnew == new: a._hdep.setdefault(o, set()).add(t)
                elif old != tself and not (B.get((old, t), set()) - {o}):
                    tp = (base.get(t) or {}).get('pdb_spelling') or ''   # X leaves with this row, but a callee the tracker names from a PDB set must not take another name
                    if tp and new != tp: bad = 'hthin: HAND pair %s -> %s: 0x%s has the PDB spelling %s; the pair would give it a second name (closure)' % (old[:40], new[:40], t.upper(), tp[:50]); break
                else: bad = 'hthin: HAND pair %s -> %s gives 0x%s a spelling it does not have (closure: the callee row must take it in this kit or land first)' % (old[:40], new[:40], t.upper()); break
                hcal.append((old, new, t))
            if bad: revert(bad); continue
            lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no]).stdout; lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % (x_, p_) for x_, p_, _ in hcal) + lm)
            r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), '--retail-addr', o, ho, no, hl, nl, lf])
            if r2.returncode != 0: revert('hthin: thin home leafeq fails: ' + (r2.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
            if DC.strength(no, nl) != 'pickany': revert('hthin: the thin home object defines %s as %s, not pick-any' % (nl[:60], DC.strength(no, nl))); continue
            hs_, hy_ = DC.read(ho); ndef = {DC.N(x['name']) for x in DC.read(no)[1].values() if x['sec'] > 0 and x['cls'] == 2}
            lost = sorted({x['name'] for x in hy_.values() if x['sec'] > 0 and x['cls'] == 2 and x['name'] != hl and DC.N(x['name']) not in ndef
                           and DC.strength(ho, x['name']) == 'strong'})
            if lost: revert('hthin: the thin home no longer defines %s (a strong external of the HEAD home)' % lost[0][:90]); continue
            ps_ = P_.get(par + '#self') or ''; hstr = {DC.N(x['name']) for x in hy_.values() if x['sec'] > 0 and x['cls'] == 2 and DC.strength(ho, x['name']) == 'strong'}
            inh = sorted({x['name'] for x in DC.read(no)[1].values() if x['sec'] > 0 and x['cls'] == 2 and x['name'] not in (ps_, nl)
                          and DC.N(x['name']) not in hstr and '?A0x' not in x['name'] and DC.strength(no, x['name']) == 'strong'})   # an anonymous-namespace name is the TU's own
            if inh: revert('hthin: the thin home inherits the parent TU\'s strong definition of %s (gate step 6b reads a parent debt as new in the home; fix the parent first)' % inh[0][:90]); continue
            hn, nn = neq_of(ho, o, hl), neq_of(no, o, nl)
            if hn is None or nn is None: revert('hthin: pk_all failed on the thin home'); continue
            gn = nn - hn; dbt = []
            if gn:   # (standing ruling: a thin row may book its parent TU's existing NEQ pick-any debt with PK_DEBT lines when each copy is
                     #  comdat_cmp IDENTICAL to the emitter's own HEAD copy; a T3 line names the parent's copy to fix)
                pho = head_obj(par, 'hparent'); pn = neq_of(pho, o, nl, False) if pho else None
                if pn is None: revert('hthin: pk_all failed on the parent HEAD object'); continue
                if gn - pn: revert('hthin: pk_all: NEQ pick-any copy %s new in the thin home TU (not the parent\'s HEAD debt)' % sorted(gn - pn)[0][1][:70]); continue
                for ad_, s_ in sorted(gn):
                    c_ = sh(['python3', os.path.join(KT, 'comdat_cmp.py'), s_, no, pho])
                    open(O + '/comdat_debt_%s_%s.txt' % (o, hashlib.sha1(s_.encode()).hexdigest()[:10]), 'w').write(c_.stdout)
                    if c_.returncode != 0: dbt = None; break
                    dbt.append((ad_, s_))
                if dbt is None: revert('hthin: a parent NEQ debt copy in the thin home is not comdat_cmp IDENTICAL to the parent HEAD copy'); continue
            a._hdebt[o] = (par, dbt)
            cobjs = sorted(set(cobj.values()))
            txt, w2 = DC._lnk(DC.lnk_dir(O, 'h_%s' % o, nl), cobjs)
            if txt is None: revert('hthin: the copy rows link did not run: ' + w2); continue
            pl_ = DC.parse_link(txt); want = {DC.N(nl)} | {DC.N(r['symbol']) for r in rs}
            if pl_['dup'] & want: revert('hthin: copy rows link: LNK2005 on %s' % sorted(pl_['dup'] & want)[0][:100]); continue
            if pl_['unres'] & want: revert('hthin: copy rows link leaves %s unresolved' % sorted(pl_['unres'] & want)[0][:100]); continue
            ok.append(o)
            for c_ in ([(x_, p_) for x_, p_, _ in hcal] or [()]): leafeq.append((o, hl, nl) + tuple(c_))   # (F6) one LEAFEQ line per callee pair, as the ordinary path
            if nl != hl: selfs[o] = (hl, nl); renames.append((hl, nl, o, o, True))
            for x_, p_, t_ in hcal: renames.append((x_, p_, o, t_, False))
            continue
        if o in gth_home or o in gth:   # --gthin: the ??_G pair (home first: rows are sorted so)
            hm = o if o in gth_home else gth[o]
            gl = {g: P_.get(g + '#self') or '' for g in (gth_home[hm])}
            bad_ = [g for g, l in gl.items() if not l.startswith('??_G')]
            if bad_: revert('gthin: the census self of %s is %s, not a ??_G' % (bad_[0], gl[bad_[0]][:60] or 'none')); continue
            cl = {g: re.match(r'\?\?_G([A-Za-z_]\w*)@', l).group(1) for g, l in gl.items()}
            hdr_ = [h_ for c_ in sorted(set(cl.values()) if o == hm else {cl[o]}) for h_ in hdr_decl(c_)]
            if hdr_: revert('gthin: a shared header declares the destructor (%s)' % hdr_[0]); continue
            lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no]).stdout; lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + lm)
            if o == hm:   # the home: its own leaf unchanged, the object equal except the ??_G COMDAT(s), each IDENTICAL to the grow row's HEAD copy
                hl = P_.get(o + '#self') or ''
                if not hl: revert('gthin: no census self (leaf) for the home'); continue
                r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), '--retail-addr', o, ho, no, hl, hl, lf])
                if r2.returncode != 0: revert('gthin: home leafeq fails: ' + (r2.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
                okr, why = DC.rest_equal(ho, no, (), changed=list(gl.values()))
                if not okr: revert('gthin: home object differs beyond its ??_G: ' + why); continue
                why = ''
                for g, l in sorted(gl.items()):
                    gho = head_obj(g, 'ghead')
                    if not gho: why = 'gthin: grow %s does not compile at HEAD' % g; break
                    c_ = sh(['python3', os.path.join(KT, 'comdat_cmp.py'), l, gho, no, '--norm-anon'])
                    open(O + '/comdat_g_%s_%s.txt' % (g, o), 'w').write(c_.stdout); a._gcmp[g] = 'IDENTICAL' if c_.returncode == 0 else 'DIFFERENT'; a._gleaf[g] = l
                    if c_.returncode != 0: why = 'gthin: the home ??_G is not comdat_cmp IDENTICAL to grow %s HEAD copy' % g; break
                if why: revert(why); continue
                hn, nn = neq_of(ho, o, hl), neq_of(no, o, hl)
                if hn is None or nn is None: revert('gthin: pk_all failed on the home'); continue
                if nn - hn: revert('gthin: pk_all: NEQ pick-any copy %s new in the home TU' % sorted(nn - hn)[0][1][:70]); continue
                ok.append(o); leafeq.append((o, hl, hl)); continue
            if hm not in ok: revert('gthin: the home %s did not prove' % hm); continue
            tt_ = open(sp, encoding='utf-8', errors='replace').read()
            if [l for l in tt_.splitlines() if l.strip() and not l.startswith('//')] != ['#include "../src/compiled/%s"' % ent[hm]['Source']]:
                revert('gthin: the row source is not the thin form (comments plus the one include of the home)'); continue
            r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), '--retail-addr', o, ho, no, gl[o], gl[o], lf])
            if r2.returncode != 0: revert('gthin: thin row ??_G leafeq fails: ' + (r2.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
            hn, nn, hh = neq_of(ho, o, gl[o]), neq_of(no, o, gl[o]), neq_of(head_obj(hm, 'ghome') or ho, o, gl[o], False)
            if hn is None or nn is None or hh is None: revert('gthin: pk_all failed on the thin row'); continue
            if nn - hn - hh: revert('gthin: pk_all: NEQ pick-any copy %s new in the thin row TU' % sorted(nn - hn - hh)[0][1][:70]); continue
            ok.append(o); leafeq.append((o, gl[o], gl[o])); continue
        # (N1_TOOLS2, N1_IDD-1) an X the new object still names only because it now DEFINES it (every entry has a section; at HEAD it was an
        # undefined reference) counts as respelt: the kit moved the losing name's body into this unit (EXTRA_RULES "A forwarder with its
        # own retail body is a row", Option S), and the row's binding at the target is P
        dfn = lambda sy, x: [s['sec'] > 0 for s in sy.values() if s['name'] == x]
        moved = lambda x: x in ns and all(dfn(nsy, x)) and not any(dfn(hsy, x))
        mp = []; seen = set()
        for ln in lns:
            if ln['X'] in hs and ln['P'] in ns and (ln['X'] not in ns or moved(ln['X'])) and (ln['X'], ln['P']) not in seen: mp.append((ln['X'], ln['P'], ln)); seen.add((ln['X'], ln['P']))
        _lf = leaf_line(open(sp, encoding='utf-8', errors='replace').read())   # a funclet row's own name
        for old, new, t in hand.get(o, []):
            if (old, new) in seen: continue
            # tools02b (S2_04-1): a HAND line whose old symbol is the owner's own self (census, at HEAD) is the self respell, whatever its target
            # column says; a line with no address target (an inline constructor's pick-any COMDAT, say) only renames inside the object (map only)
            if old == (P_.get(o + '#self') or ''): ln = dict(owner=o, target=o, X=old, P=new, self='y')
            elif not re.fullmatch(r'[0-9a-f]{8}', t or ''): ln = dict(owner=o, target='', X=old, P=new, self='n', maponly='y')
            else: ln = dict(owner=o, target=t, X=old, P=new, self='n')
            if not P_.get(o + '#self') and new == _lf: ln['fs'] = 'y'   # the parent's own name in a funclet row: the self of the leafeq proof only, no self line
            mp.append((old, new, ln)); seen.add((old, new))
        if o in fun_: mp = unwind_self(o, P_.get(o + '#self') or ssl_.get(o), selfs, ent, hs, ns, mp)
        if not mp and not pairless(o, eqd, num, model): revert('no kit pair is respelt in the new object (X still present or P absent)'); continue
        # 4. second-target refusal and one-target X
        bad = ''
        for x, p, ln in mp:
            xt = {t for s, t in P_.get(o, []) if NUM.N(s) == NUM.N(x)}   # without the ?A0x digits, which every file has anew: a HAND line cannot know the census's
            if len(xt) > 1: bad = '%s is bound at %d targets in this row (the rename would move all)' % (x[:60], len(xt)); break
            if ln.get('maponly') or ln.get('unit'): continue
            far = tgt_of.get(p, set()) - {ln['target']}
            if far and not PER_TU.match(p) and not standin(p):   # (account B, B_SH_PLACEMENT_2) a name that changes owner inside this build
                vac = handed_over(p, far, B, wit, P_, rows, L, hand); far -= set(vac); a._vac += [(o, p, t_, need) for t_, need in sorted(vac.items())]
            if far and static_self(o, x, p, ln, P_.get(o + '#self') or '', nsy):
                print('%s: its self %s is a file static in the new object; the name at %s is another function' % (o, p[:60], ','.join(sorted(far)[:3]))); continue
            if far and xt == {ln['target']} and static_callee(p, ln['target'], no, nsy, tgt_of):   # xt: the measured address; another function can have the same bytes
                print('%s: %s, which it calls at %s, is a file static of the new object with the body Fable.exe has there; the name at %s is another function' % (o, p[:60], ln['target'], ','.join(sorted(far)[:3]))); continue
            if far and not PER_TU.match(p) and not standin(p): bad = 'second target: %s is already bound at %s' % (p[:60], ','.join(sorted(far)[:3])); break
        if bad: revert(bad); continue
        # 3. proof
        _hs = head_leaf(o, P_, open(sp, encoding='utf-8', errors='replace').read(), mp)
        mf = O + '/%s.map' % o
        open(mf, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % (x, p) for x, p, _ in mp))
        lm = sh(['python3', os.path.join(KT, 'lmap.py'), ho, no, mf]).stdout   # leaf keys read through the rename map (a respelt self's labels)
        # (B, 2026-12-22) with --tables, as land_check step 7c: a changed header renumbers the `$T` labels (EH tables) with the `$L` ones
        open(mf, 'a').write(sh(['python3', os.path.join(KT, 'lmap.py'), '--tables', ho, no, mf]).stdout)
        r = sh(['python3', os.path.join(CO, 'objeq_rename.py'), ho, no, mf]); proof = 'objeq'
        head_ = (head_bytes(sp) or b'').decode('utf-8', 'replace'); nopt = []
        if o in num:
            os.makedirs(O + '/num', exist_ok=True); nt = tables(O + '/num', [(p, t) for _, p, _, t, _ in renames if t] + [(p, ln['target']) for _, p, ln in mp if ln['target']] + [(x[3], x[2]) for x in nlines])
            nh, nt = nt; ns = [(t, p) for _, p, _, t, _ in renames if t]
            nopt, why = NUM.options(nd, o, os.environ.get('FABLE_EXE', 'Fable.exe'), nt, 'eh' if FR.is_funclet(head_) else '')
            if why or r.returncode == 0: revert(why or '%s names the row, but its object is HEAD\'s: the number is still there' % NUM.FILE); continue
            nopt = nopt + class_table_option(O + '/num', o, no, num[o], nt, ns, nh)
        if o in tsi:   # TEXT_SITE.tsv (kit/text_site.py): the same function and options as the gate
            os.makedirs(O + '/tsi', exist_ok=True); th, tn = tables(O + '/tsi', [(p, t) for _, p, _, t, _ in renames if t] + [(p, ln['target']) for _, p, ln in mp if ln['target']]); tm = O + '/tsi/names_head.tsv'; open(tm, 'wb').write(head_bytes('rebuild/candidates/manual/naming/status/NAMES.tsv') or b'')
            topt, why = TSI.options(td, o, os.environ.get('FABLE_EXE', 'Fable.exe'), th, tn, tm, 'ghidra_out', 'eh' if FR.is_funclet(head_) else '')
            if why or r.returncode == 0: revert(why or '%s names the row, but its object is HEAD\'s: the text is still there' % TSI.FILE); continue
            nopt = nopt + topt
        if r.returncode != 0 and FR.is_funclet(head_):   # (B and A, 2026-12-22) never the plain leafeq: it does not read .text$x, where the funclet stands
            why = 'objeq_rename fails: ' + (r.stdout.strip().splitlines() or ['?'])[-1][:120]
            fk = funclet_kit(O + '/funclet_kit', a, rows, leafeq); ptx = lambda s: (head_bytes('rebuild/src/compiled/' + s) or b'').decode('utf-8', 'replace')
            flp, flc, off, w2 = funclet_plan(o, head_, open(sp, encoding='utf-8', errors='replace').read(), FR.unit_rows(FR.option_s(fk + '/OPTION_S.tsv')), FR.leafeq_rows(fk),
                                             self_lines(), hsy, mp, ptx(FR.included(head_)), leafeq)
            if w2: revert(why + '; ' + w2); continue
            lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % c for c in flc) + lm)
            r2 = sh(['python3', os.path.join(KT, 'leafeq.py')] + FR.options(FR.address(FR.included(head_)), off, fk) + site_options(fk, o, [(p, t) for _, p, _, t, _ in renames] + [(p, ln['target']) for _, p, ln in mp]) + [ho, no, flp[0], flp[1], lf])
            if r2.returncode != 0: revert(why + '; leafeq --eh fails: ' + funclet_reason((r2.stdout or r2.stderr).splitlines())); continue
            proof = 'leafeq --eh'
        elif r.returncode != 0:
            selfm, calls = leafeq_plan(mp, P_.get(o + '#self') or '')
            if selfm is None: selfm, calls = leafeq_plan(mp, _hs)   # a funclet row without a self line
            if o in num or o in model: selfm, calls = leafeq_plan(mp, _hs, True)   # the unchanged self needs no pair
            if selfm is not None:   # (N1_TOOLS5, N1_K6P; cap lifted 2026-12-18) any number of callee pairs: gate step 7d reads every LEAFEQ line
                lf = O + '/%s.leafmap' % o; open(lf, 'w').write('old\tnew\n' + ''.join('\t'.join(c + OFFS.get((o,) + c, ())) + '\n' for c in calls) + lm)   # sixth LEAFEQ column
                r2 = sh(['python3', os.path.join(KT, 'leafeq.py'), '--retail-addr', o] + nopt + [ho, no, selfm[0], selfm[1], lf])
                if r2.returncode == 0: proof = 'leafeq'
                elif o in tsi: revert('leafeq --text-site fails: ' + '; '.join([l for l in (r2.stdout or r2.stderr).splitlines() if not l.startswith('LEAFEQ')][:3])[:400]); continue
                elif o in num: revert('leafeq --number-symbol fails: ' + '; '.join([l for l in (r2.stdout or r2.stderr).splitlines() if not l.startswith('LEAFEQ')][:3])[:400]); continue
                else: revert('objeq_rename and leafeq fail: ' + (r.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
            else: revert('objeq_rename fails: ' + (r.stdout.strip().splitlines() or ['?'])[-1][:120]); continue
        # 5. pk_all --leaf (land_check step 5 for an owner): a NEQ pick-any copy the new object has and HEAD's lacks under the map is gained
        #    (n06 dropped 0x00599D5C / 0x0066BDF0 for this: a same-TU callee copy NEQ at HEAD under the old name reads as gained under the new)
        sm = dict((x, p) for x, p, _ in mp); hl = _hs; nl = sm.get(hl, hl)
        pk = os.path.join(LT, 'pk_all/pk_all.py')
        hk = sh(['python3', '-I', '-B', pk, ho, o, '--leaf=' + hl, '--tsv']).stdout; nk = sh(['python3', '-I', '-B', pk, no, o, '--leaf=' + nl, '--tsv']).stdout
        lost = [w for w, x, lf_ in (('HEAD', hk, hl), ('new', nk, nl)) if not leaf_named(x, lf_)]
        if lost: revert('pk_all: the row\'s own function is not in the %s object under the leaf given (%s): pk_all graded another function' % (lost[0], (hl if lost[0] == 'HEAD' else nl)[:90])); continue
        neq = lambda txt, m: {(q[2], m.get(q[-1], q[-1])) for q in (l.split('\t') for l in txt.splitlines()) if q and q[0] == 'NEQ' and len(q) > 2}
        gained = sorted(neq(nk, {}) - neq(hk, {}))   # not mapped: a NEQ copy the respell renames counts as gained (n06's reading of the gate)
        # (N1_TOOLS2) a moved X (its body now defined here) is read by pk_all against X's HEAD address, the target it no longer names; its
        # own retail address is a new row of the kit, which the shared gate's step 5 grades with the kit's SELF_SYMBOLS applied
        mvd = {x for x, p, ln in mp if moved(x)}
        gained = [g for g in gained if g[1] not in mvd]
        rwhy = {}; keepr = []   # (account B, 2026-12-23) a copy read at an address its name has only until this kit lands
        for g in gained:
            if (o, g[1]) in PKD: keepr.append(g); rwhy[g] = 'it has a --pk-debt line'; continue   # booked debt is read below, not excused here
            need, why = retired_copy(o, g[1], g[0], mp, no, B, wit, P_, rows, L, hand)
            if why: keepr.append(g); rwhy[g] = why
            else: a._retc.append((o, g[1], g[0], need))
        gained = keepr
        if gained and PKD:   # --pk-debt (coordinator ruling 2026-12-18): an unreferenced copy identical to a landed emitter's is booked debt
            keepg = []
            for g in gained:
                e = PKD.get((o, g[1]))
                why = pk_debt_check(o, g[1], no, open(sp, encoding='utf-8', errors='replace').read(), e, ent,
                                    lambda r: emitter_obj(r, O, ent, hdrs) if r in ent else None)
                if why: keepg.append(g); a._pkwhy[(o, g[1])] = why
                else: a._pkdebt.append((o, g[1], e, g[0]))
            gained = keepg
        if HARM:   # --harmless: the home is compiled from this tree, which has the kit's texts. A named copy that HEAD's object has under the same name is read
            keepg = []   # too: when its bytes change, gate step 5 counts it like a new one (kit/debt_changed.py), and a line that does not hold must not stay
            for g in gained + sorted(g for g in neq(nk, {}) - set(gained) if g in neq(hk, {}) and HARM.named(a.harmless, o, g[0], g[1])):
                if not HARM.named(a.harmless, o, g[0], g[1]): keepg.append(g); continue
                hob = os.path.join(O, '%s.harm.obj' % g[0]); hok = os.path.exists(hob) or g[0] in ent and cc('rebuild/src/compiled/' + ent[g[0]]['Source'], hob, ent[g[0]])
                why = HARM.check(a.harmless, o, g[0], g[1], no, nk, hob if hok else None, ROOT, harm_order)
                if why: keepg.append(g); a._pkwhy[(o, g[1])] = 'refused as a harmless copy: ' + why
                else: a._harm.append((o, g[1], g[0]))
            gained = keepg
        if gained:
            a._pkdebt[:] = [d for d in a._pkdebt if d[0] != o]; a._harm[:] = [d for d in a._harm if d[0] != o]; a._retc[:] = [d for d in a._retc if d[0] != o]
            pw = a._pkwhy.get((o, gained[0][1]))
            print('%s: the copy of %s counts, compared at %s: %s' % (o, gained[0][1][:90], gained[0][0], rwhy.get(gained[0], '-')))
            revert('pk_all: NEQ pick-any copy %s @ %s in this TU is new under its name (HEAD debt renamed: it needs its own fix first, or a replace line and a coordinator call)%s' % (gained[0][1][:70], gained[0][0], ('; ' + ('' if pw.startswith('refused as') else '--pk-debt: ') + pw) if pw else '')); continue
        ok.append(o)
        for x, p, ln in mp:
            renames.append((x, p, o, ln['target'], ln.get('self') == 'y'))
        if proof == 'leafeq --eh':
            for c in (flc or [()]): leafeq.append((o, flp[0], flp[1]) + tuple(c))
        if proof == 'leafeq':
            selfm = [(x, p) for x, p, ln in mp if 'y' in (ln.get('self'), ln.get('fs'))]; calls = [(x, p) for x, p, ln in mp if 'y' not in (ln.get('self'), ln.get('fs'))]
            if not selfm: selfm = [(hl, hl)]   # (N1_IDB) binder leafeq: head_leaf = new_leaf = the unchanged self
            for c in (calls or [()]): leafeq.append((o, selfm[0][0], selfm[0][1]) + tuple(c) + (OFFS.get((o,) + tuple(c), ()) if c else ()))   # one LEAFEQ line per callee pair
        for x, p, ln in mp:
            if ln.get('self') == 'y': selfs[o] = (x, p)
    for hm, gs in sorted(gth_home.items()):   # --gthin: a home whose thin row did not prove goes back too (the pair is one edit)
        if hm in ok and not all(g in ok for g in gs):
            ok.remove(hm); leafeq[:] = [x for x in leafeq if x[0] != hm]
            subprocess.run(['git', 'checkout', '-q', '--', 'rebuild/src/compiled/' + ent[hm]['Source']])
            left.append((dict(owner=hm, target='-', X='-', P='-'), 'gthin: a thin row of this home did not prove (%s)' % ','.join(g for g in gs if g not in ok)))
            for g in [g for g in gs if g in ok]:   # its other thin rows compiled against the edited home: back as well
                ok.remove(g); leafeq[:] = [x for x in leafeq if x[0] != g]
                subprocess.run(['git', 'checkout', '-q', '--', 'rebuild/src/compiled/' + ent[g]['Source']])
                left.append((dict(owner=g, target=hm, X='-', P='-'), 'gthin: its home %s went back (another thin row of it failed)' % hm))
    while hth:   # --hthin: a home and its copy rows are one edit: any of them failing sends the whole group back (to a fixpoint: a copy row may serve two homes)
        moved_ = False
        for hm, rs in sorted(hth.items()):
            grp = [hm] + sorted({r['copy'].lower() for r in rs if r['copy'].lower() in rows})
            if all(g in ok for g in grp) or not any(g in ok for g in grp): continue
            for g in grp:
                if g in ok:
                    ok.remove(g); leafeq[:] = [x for x in leafeq if x[0] != g]; selfs.pop(g, None); renames[:] = [x for x in renames if x[2] != g]
                    subprocess.run(['git', 'checkout', '-q', '--', 'rebuild/src/compiled/' + ent[g]['Source']])
                    left.append((dict(owner=g, target=hm, X='-', P='-'), 'hthin: another row of home %s did not prove (%s)' % (hm, ','.join(x for x in grp if x not in ok))))
            moved_ = True
            for c in {r['copy'].lower() for r in rs}:   # every other home this copy row serves goes back too
                for r2 in hcopy[c]:
                    if r2['home'].lower() != hm and r2['home'].lower() in ok:
                        h2 = r2['home'].lower(); ok.remove(h2); leafeq[:] = [x for x in leafeq if x[0] != h2]; selfs.pop(h2, None)
                        subprocess.run(['git', 'checkout', '-q', '--', 'rebuild/src/compiled/' + ent[h2]['Source']])
                        left.append((dict(owner=h2, target=c, X='-', P='-'), 'hthin: copy row %s went back with home %s' % (c, hm)))
        if not moved_: break
    while True:   # (F6 closure) a thin home whose callee pair rests on a callee row of this kit goes back when that row did not prove
        back = [o_ for o_ in ok if any(t_ not in ok for t_ in a._hdep.get(o_, ()))]
        if not back: break
        for o_ in back:
            ok.remove(o_); leafeq[:] = [x for x in leafeq if x[0] != o_]; selfs.pop(o_, None); renames[:] = [x for x in renames if x[2] != o_]
            subprocess.run(['git', 'checkout', '-q', '--', 'rebuild/src/compiled/' + ent[o_]['Source']])
            left.append((dict(owner=o_, target='-', X='-', P='-'), 'hthin: a callee row of this kit that a HAND pair of the home rests on did not prove (%s)' % ','.join(sorted(t_ for t_ in a._hdep[o_] if t_ not in ok))))
    for o_ in parentless(inc_, src2a, ok):   # a row of the kit went back after its proof, and with it the only changed source this row includes
        if o_ not in ok: continue
        ok.remove(o_); leafeq[:] = [x for x in leafeq if x[0] != o_]; selfs.pop(o_, None); renames[:] = [x for x in renames if x[2] != o_]
        subprocess.run(['git', 'checkout', '-q', '--', 'rebuild/src/compiled/' + ent[o_]['Source']]); print('%s leaves the kit again: no source it includes changes any more' % o_)
    lost = handover_open(a._vac, ok)
    if lost: sys.exit('a name changes owner in this kit, but the old address keeps it: ' + '; '.join(lost[:5]))
    lost = retired_open(a._retc, ok)
    if lost: sys.exit('a skipped copy keeps its old address: ' + '; '.join(lost[:5]))
    if hard: sys.exit('--headers: the changed headers reach rows that do not prove (%s); fix the headers or the rows and build again'
                      % '; '.join('%s: %s' % (o, w[:100]) for o, w in hard[:5]))
    # lines of rows the agent never edited
    for ln in L:
        if ln['X'] != '-' and ln['owner'] not in rows and ln['owner'] not in {l[0]['owner'] for l in left}: left.append((ln, 'not edited'))
    left += decl_skip
    lost = sorted(set(num) - set(ok))
    if lost: write_left(a.out, left); sys.exit('%s names rows that did not prove: ' % NUM.FILE + '; '.join('%s: %s' % (o, next((w for ln, w in left if ln['owner'] == o), '?')[:300]) for o in lost))
    lost = sorted(tsi - set(ok))
    if lost: write_left(a.out, left); sys.exit('%s names rows that did not prove: ' % TSI.FILE + '; '.join('%s: %s' % (o, next((w for ln, w in left if ln['owner'] == o), '?')[:300]) for o in lost))
    assemble(a, ent, L, ok, renames, leafeq, selfs, B, tab, wit, base, left)

NO_LEAF = 'OWNERS.tsv: no self, no self_symbols line and no // Leaf: line for %d owner rows (add the // Leaf: line to each source): %s'
def self_lines():
    # (P2_VIL_4) an owner reached only by map-only HAND lines has no '#self' in head_pairs.json: its leaf is its unchanged self (self_symbols.tsv)
    return {q[0]: q[1] for q in (l.split('\t') for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]) if len(q) > 1}
def owner_leaf(o, P_, sself, ent, out=''):
    """the leaf OWNERS.tsv gives an owner whose self the kit does not respell: census self, self_symbols line, or (NE2_STREAMER_1, 2026-12-22: an EH
    funclet row has no self line) the `// Leaf:` line of its source, the staged one first; '' when it has none of the three"""
    x = P_.get(o + '#self') or sself.get(o)
    if x: return x
    for d in ([os.path.join(out, 'stage', 'rebuild', 'src', 'compiled')] if out else []) + [os.path.join('rebuild', 'src', 'compiled')]:
        f = os.path.join(d, ent[o]['Source']) if o in ent else ''
        m = re.search(r'^// Leaf:[ \t]*(\S+)', open(f, encoding='utf-8', errors='replace').read(), re.M) if os.path.isfile(f) else None
        if m: return m.group(1)
    return ''
def leafless(rows, P_, sself, ent):
    """(GEN_CTR_1, 2026-12-22) the rows that would stop OWNERS.tsv after every proof has run (78 minutes for 1,270 rows): asked before the first compile.
    A self respell starts from the census self, so a row without one gets no leaf during the proofs either."""
    return sorted(o for o in rows if not owner_leaf(o, P_, sself, ent))

def unit_of(o, ent):
    """the source file that is compiled for the row: its own, or the end of its chain of `#include "../src/compiled/..."` lines (Option S and EH funclet rows)"""
    s = ent[o]['Source'] if o in ent else ''; seen = set()
    while s and s not in seen:
        seen.add(s); f = os.path.join('rebuild', 'src', 'compiled', s)
        m = re.search(r'^[ \t]*#[ \t]*include[ \t]*"\.\./src/compiled/([^"]+)"', open(f, encoding='utf-8', errors='replace').read(), re.M) if os.path.isfile(f) else None
        if not m: break
        s = m.group(1)
    return s
def unit_rename(o, x, selfs, ent):
    """(q, new name) when x, the name of row o, is the old self of another row q of the same unit that selfs {row: (old, new)} respells; else None"""
    n = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s or '')
    return next(((q, p) for q, (y, p) in sorted(selfs.items()) if x and q != o and n(x) == n(y) != n(p) and unit_of(q, ent) == unit_of(o, ent) != ''), None)
def unwind_self(o, x, selfs, ent, hs, ns, mp):
    """(NE3_ITEM_TABLE_1, 2026-12-23) an EH funclet row is graded inside its parent's object and carries the parent's name: when the parent's self is respelt,
    the row takes the same respell without a line of its own in KIT.tsv or HAND.tsv. mp with that self line. It names no target: the name's address
    is the parent's, and a reloc_bindings line for the unwind row would give it a second one."""
    u = unit_rename(o, x, selfs, ent)
    if not u or x not in hs or u[1] not in ns: return mp
    return [(a, b, l) for a, b, l in mp if (a, b) != (x, u[1])] + [(x, u[1], dict(owner=o, target='', X=x, P=u[1], self='y', unit=u[0]))]
STALE = 'a row keeps the name that a row of the same unit gives up in this kit, and its object no longer defines it (gate step 5, "pk leaf line"); an unwind row needs its self_symbols line or a new // Leaf: line, another row its own self line in KIT.tsv or HAND.tsv: '
def stop_stale(rows, leaf, selfs, ent):
    """stops the build when a row of the kit would keep such a name in OWNERS.tsv. leaf: {row: the name OWNERS.tsv gives it}. A row with a self line of
    its own for that name passes: its proof reads the name in the row's own object. (account C, 2026-12-23; first case C_ATEXIT_1: two rows with an object
    each at HEAD, both named _$E1, become thin rows of one unit, where the first is _$E1 and the second _$E4)"""
    bad = [(o, leaf.get(o)) + u for o in sorted(rows) if o not in selfs or selfs[o][1] != leaf.get(o) for u in [unit_rename(o, leaf.get(o), selfs, ent)] if u]
    if bad: sys.exit(STALE + '; '.join('%s has %s, 0x%s is now %s' % (o, x[:90], q.upper(), p[:90]) for o, x, q, p in bad[:10]) + (' (%d rows)' % len(bad) if len(bad) > 10 else ''))
def planned(rows, L, hand, P_, sself, ent, fun):
    """({row: leaf}, {row: (old, new)}) as KIT.tsv and HAND.tsv ask for, before any proof has run; an unwind row with a self line follows its parent"""
    d = {l['owner']: (l['X'], l['P']) for l in L if l.get('self') == 'y' and l['X'] != '-'}
    for o in rows:
        for old, new, _ in hand.get(o, []):
            if old == P_.get(o + '#self'): d[o] = (old, new)
    own = {o: d[o][1] if o in d else owner_leaf(o, P_, sself, ent) for o in rows}
    for o in fun:
        u = unit_rename(o, P_.get(o + '#self') or sself.get(o), d, ent) if o not in d else None
        if u: own[o] = u[1]
    return own, d
MULTI = 'PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x%s.'
def self_multi_ok(selfs, fun, ent, have=()):
    """the SELF_MULTI_OK.tsv lines (gate step 3c) for the unwind rows whose self is respelt: one for the row and one for its parent; the author's lines come first"""
    out = [tuple(x) for x in have]; got = {x[:2] for x in out}
    for o in sorted(set(fun) & set(selfs)):
        p = selfs[o][1]; par = next((q for q in sorted(selfs) if q not in fun and selfs[q][1] == p and unit_of(q, ent) == unit_of(o, ent)), '')
        for q in (o, par) if par else ():
            if (p, q) not in got: got.add((p, q)); out.append((p, q, MULTI % par.upper()))
    return out

def real_renames(renames, selfs):
    """(account B, 2026-12-23; first case B_PRIMHANDLE_3) (the RENAME.tsv entries, the RENAMED.tsv lines) without identity lines. A HAND line old == new names a
    row that is edited and keeps its name: its proof runs and LEAFEQ.tsv, OWNERS.tsv and SELF_SYMBOLS.tsv take it, but it renames nothing. In the
    rename lists gate step 3b would take the kept name for an old one and find the row's own table line (RESIDUAL)."""
    return [q for q in renames if q[0] != q[1]], [(x, o) for o, (x, p) in selfs.items() if x != p]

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
    for f in AUTHOR_FILES:
        hf = os.path.join(os.path.dirname(os.path.abspath(a.kit)), f)
        if os.path.exists(hf) and not os.path.exists(os.path.join(out, f)): shutil.copy(hf, out)
    P_ = json.load(open(os.path.join(out, '_work', 'head_pairs.json')))['pairs']
    sself = self_lines()
    leaf_ = {o: selfs[o][1] if o in selfs else owner_leaf(o, P_, sself, ent, out) for o in ok}
    nol = sorted(o for o in ok if not leaf_[o])
    if nol: sys.exit(NO_LEAF % (len(nol), ' '.join(nol)))   # build() asks the same before the proofs (leafless)
    stop_stale(ok, leaf_, selfs, ent)   # build() asks the same with the planned names
    fun = {o for o in ok if FR.is_funclet(FR.row_text(o))}; smf = 'SELF_MULTI_OK.tsv'
    sma = next((os.path.join(x, smf) for x in (out, os.path.dirname(os.path.abspath(a.kit))) if os.path.exists(os.path.join(x, smf))), '')
    sml = self_multi_ok(selfs, fun, ent, [l.split('\t') for l in open(sma, encoding='utf-8').read().splitlines()[1:] if l.strip()] if sma else [])
    if sml: W(smf, 'symbol\taddress\treason\n', sml)
    W('OWNERS.tsv', 'address\tleaf\n', [(o, leaf_[o]) for o in ok])
    rn_, rd_ = real_renames(renames, selfs)
    W('RENAME.tsv', 'old\tnew\taddress\tnote\n', [(x, p, o, ('the self' if s else ('the call / reference to 0x' + t.upper()) if t else 'a definition inside the object with no retail target (HAND, map only)') + ' (respell_batch)') for x, p, o, t, s in rn_])
    W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [tuple(x) for x in leafeq])
    # tools02d: the self line keeps the row's HEAD grade (an objeq-equal respell does not change it; S2_HDRA's MATCH rows), else RELOCATION_MATCH
    hgrade = {q[0]: q[2] for q in (l.split('\t') for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]) if len(q) > 2 and q[2] in ('MATCH', 'RELOCATION_MATCH')}
    W('SELF_SYMBOLS.tsv', '', [(o, p, 'RELOCATION_MATCH' if o in getattr(a, '_num', {}) else hgrade.get(o, 'RELOCATION_MATCH'), 'Unwind@' + o if o in fun else p) for o, (x, p) in selfs.items()])
    W('RENAMED.tsv', 'old_symbol\ttarget\n', rd_)
    # table: per (X, T) respelt
    done = collections.defaultdict(set)
    for x, p, o, t, s in renames:
        if NUM.N(x) == NUM.N(p): continue   # (P2_VIL_4) an identity HAND line (old == new) respells nothing: no table delete for its binding; nor does a new ?A0x hash (below)
        if re.fullmatch(r'[0-9a-f]{8}', t or ''): done[(x, t)].add(o)
    tch, moves_pred = [], {}
    tabset = {(q[0], q[1]) for q in tab if len(q) > 1}
    for (x, t), os_ in sorted(done.items()):
        rem = sorted(B.get((x, t), set()) - os_ - ({t} if x == P_.get(t + '#self') else set()))
        if (x, t) in tabset:
            if not rem: tch.append(('delete', x, t, wit[(x, t)], 'respell_batch %s: every binder of this spelling is respelt (%s)' % (kid, ','.join(sorted(os_)))))
            elif wit[(x, t)] in os_: tch.append(('rewitness', x, t, rem[0], 'respell_batch %s: the witness is respelt; %d binders remain' % (kid, len(rem))))
    # (account B, 2026-12-23; first case B_CALLERNAMES_2) anonymous-namespace names count as one name without their ?A0x hash, which every file has anew:
    # apply_table.py refuses the second line of such a name as a duplicate, be the first at HEAD or in this kit
    hasn = {(NUM.N(x), t) for x, t in tabset}
    for x, p, o, t, s in renames:
        if not re.fullmatch(r'[0-9a-f]{8}', t or ''): continue   # tools02b (S2_04-1): a map-only rename has no retail target, so no table line
        if (NUM.N(p), t) not in hasn and not per_file(p) and not any(c[0] == 'add' and NUM.N(c[1]) == NUM.N(p) and c[2] == t for c in tch):
            tch.append(('add', p, t, o, 'respell_batch %s: the PDB spelling, bound by %s' % (kid, o)))
    tch += number_adds(getattr(a, '_num', {}), ok, tabset, tch)
    tch, rok = residual_ok(tch, ent, files, P_, left, L, rd_, done)
    tch = definer_check(tch, ok, out, B, tabset)   # (N4_TOOLS1) a delete also needs no definer / referencer left, not only no census binder
    lost = handover_open(a._vac, ok, tabset, tch)
    if lost: sys.exit('a name changes owner in this kit, but the old address keeps it: ' + '; '.join(lost[:5]))
    lost = retired_open(getattr(a, '_retc', []), ok, tabset, tch)
    if lost: sys.exit('a skipped copy keeps its old address: ' + '; '.join(lost[:5]))
    W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', tch)
    W('RESIDUAL_OK.tsv', 'symbol\treason\n', rok)
    pkd = [d for d in getattr(a, '_pkdebt', []) if d[0] in ok]   # --pk-debt: the booked copies of rows that proved
    if pkd:
        W('PK_DEBT.tsv', 'address\tsymbol\temitter\n', [(o, s, e) for o, s, e, _ in pkd])
        W('T3_ADD.tsv', 'source\taddress\tunit\treason\n', [(kid, '0x' + t.upper(), 'pick-any debt (copy)', 'unreferenced pick-any NEQ copy %s gained by row 0x%s '
          '(only its own .debug$F / associative sections refer to it), emitted by 1 row(s): %s, comdat_cmp IDENTICAL to landed 0x%s\'s copy; booked by respell_batch --pk-debt '
          '(coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt' % (s, o.upper(), o.lower(), e.upper())) for o, s, e, t in pkd])
    harm = [d for d in getattr(a, '_harm', []) if d[0] in ok]   # --harmless: copies of rows that proved; a home of this kit must have proved too
    lost = sorted({t for _, _, t in harm if t in {l['owner'] for l in L} and t not in ok})
    if lost: sys.exit('--harmless: the home did not prove, so its copy has no landed function of the name: ' + ', '.join(lost))
    print('harmless copies accepted: %d' % len(harm) + ''.join('\n  %s: %s @ %s' % (o, s, t) for o, s, t in harm)) if a.harmless else None
    if a.harmless:
        for f in ('DIFFCOPY_REF.tsv', 'DIFFCOPY_OK.txt'): shutil.copy(os.path.join(a.harmless, f), os.path.join(out, f))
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
    defs = owner_definers(open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:], ok, [p for o, (x, p) in selfs.items()])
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
    osl |= definer_units(defs, ok, FR.row_text)   # (account B, 2026-12-23, B_CALLERNAMES_2) definers outside the kit that compile a kit row's file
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
        for t in ('apply_new_rows.py', 'catalog_reindent.py', 'comdat_cmp.py', 'leafeq.py', 'size_stretch.py', 'leafeq_eh.py', 'leafeq_site.py', 'number_symbol.py', 'text_site.py', 'funclet_row.py', 'home_change.py', 'lmap.py', 'hdr_gate.py', 'strongdef_check.py', 'harmless_copy.py'): shutil.copy(os.path.join(KT, t), os.path.join(out, 'tools', t))
        shutil.copy(os.path.join(CO, 'objeq_rename.py'), os.path.join(out, 'tools', 'objeq_rename.py'))
    else: shutil.copy(os.path.join(KT, 'land_check.stub.sh'), os.path.join(out, 'land_check.sh'))
    # check the prediction with the tracker on the worktree, the kit's tables applied (then restored)
    chk = verify_moves(out, tch, selfs, moves_pred)
    n_l = sum(1 for _ in open(os.path.join(out, 'LEFT.tsv'))) - 1
    rd = os.path.join(out, 'README.md')
    if not os.path.exists(rd):
        open(rd, 'w').write('# Kit %s (respell_batch.py)\n\nRows proven: %d; lines left: %d (LEFT.tsv); predicted moves: %d; tracker check: %s.\n'
                            % (kid, len(ok), n_l, len(moves_pred), chk))
    if a.harmless:
        cures = [l for p_ in sorted(glob.glob(os.path.join(a.harmless, 'README*'))) for l in open(p_, encoding='utf-8').read().splitlines() if 'Cures tried for 0x' in l]
        have = open(rd, encoding='utf-8').read(); cures = [l for l in cures if l not in have]
        if cures:
            with open(rd, 'a', encoding='utf-8') as f: f.write('\n**Harmless copies (DIFFCOPY_OK.txt).**\n' + ''.join(l + '\n' for l in cures))
    retc = [d for d in getattr(a, '_retc', []) if d[0] in ok]
    for d in retc: print('skipped copy: ' + retired_text(d))
    if retc and '**Copies.**' not in open(rd, encoding='utf-8').read():
        with open(rd, 'a') as f: f.write('\n**Copies.**\n' + ''.join('- ' + retired_text(d) + '\n' for d in retc))
    if getattr(a, '_decl', None):   # --decl: the proven copies (by copy row AND symbol: a skipped symbol of a proven row is not one) with their checks
        import decl_check as DC
        oks = set(ok); dk = [r for r in a._decl if r['copy'].lower() in oks and (r['copy'].lower(), r['symbol']) in a._dapplied]
        cols = [c for c in a._decl[0].keys()] + ['copy_kind', 'census_calls_home', 'comdat_cmp_vs_home', 'home_self']
        with open(os.path.join(out, 'DECL.tsv'), 'w') as f:
            f.write('\t'.join(cols) + '\n')
            for r in dk:
                k = (r['copy'].lower(), r['symbol'])
                f.write('\t'.join([r.get(c, '') for c in cols[:-4]] + [a._dkind.get(k, '-'), 'yes' if a._dcall.get(k) else 'no', a._dcmp.get(k, '-'),
                                   ('not the symbol: ' + a._dnote[k]) if k in a._dnote else 'yes']) + '\n')
        cl, part = DC.decl_summary(a._decl, {(r['copy'].lower(), r['symbol']) for r in dk})
        npk = sum(1 for r in dk if a._dkind.get((r['copy'].lower(), r['symbol'])) == 'pickany')
        with open(rd, 'a') as f:
            f.write('\n**Declaration edits (owner 2026-12-18, strong local copies rule 1%s).** %d copy rows (%d copies: %d strong%s) turn their own copy into the '
                    'shared declaration. Per row: the leaf is byte- and relocation-identical (LEAFEQ.tsv); the rest of the object is unchanged except that the '
                    'copies, the pick-any COMDATs only they used (inline helpers, literals, vftables) and file-static data only they read are gone (decl_check.rest_equal); the home object '
                    'defines the symbol, and the row + home link (rule b, no /FORCE:MULTIPLE) has no LNK2005 or unresolved error on the symbol and gains no '
                    'LNK2005 over the HEAD row (other clashes the two objects already had at HEAD stay, logs/checks); the census reference calls the home or '
                    'the copy is comdat_cmp IDENTICAL (rule c, DECL.tsv columns); no Option S row includes the source and no emitter booking names it (rule d).\n\n'
                    'duplicates cleared: %d (symbols whose every DECL.tsv copy proved; the planner must list every non-home definer of a symbol: this build '
                    'cannot see rows outside DECL.tsv)%s\n'
                    % (' and 4' if npk else '', len({r['copy'] for r in dk}), len(dk), len(dk) - npk, (', %d pick-any against a strong home (rule 4)' % npk) if npk else '',
                       len(cl), ('; not cleared (a planned copy did not prove): %d' % len(part)) if part else ''))
    if getattr(a, '_gthin', None):   # --gthin: the ??_G pairs that proved
        oks = set(ok); gp = [r for r in a._gthin if r['grow'].lower() in oks and r['home'].lower() in oks]
        with open(os.path.join(out, 'GTHIN.tsv'), 'w') as f:
            f.write('grow\thome\tcomdat_cmp_home_vs_grow\n')
            for r in gp: f.write('%s\t%s\t%s\n' % (r['grow'].lower(), r['home'].lower(), a._gcmp.get(r['grow'].lower(), '-')))
        # the home's ??_G copy is a no-home pick-any copy the leaf reaches through the vftable (gate step 5): booked at the ??_G row's retail
        # address (the nohome_copies.tsv `addr:` form of N1_E1FIX / P5C_HEAP_2), so step 5 grades it against retail
        with open(os.path.join(out, 'NOHOME_BOOK.tsv'), 'w') as f:
            f.write('symbol\tshape\tsource\tnote\n')
            for r in gp:
                g, h = r['grow'].lower(), r['home'].lower(); s_ = a._gleaf.get(g, '')
                if s_: f.write('%s\taddr:%s\t%s\tslot 0 of the vftable the home 0x%s stores (reached by its leaf); the ??_G row 0x%s is an Option S thin row of the home and its scalar body grades EQ there\n'
                               % (s_, g, kid, h.upper(), g.upper()))
        if gp:
            with open(rd, 'a') as f:
                f.write('\n**??_G thin rows (coordinator ruling 2026-12-18).** %d ??_G rows become Option S thin rows of %d homes (the 0x004FB310 form, '
                        'OPTION_S.tsv). Each home drops its local model\'s user-declared virtual destructor (no shared header declares it): its leaf is '
                        'leafeq-equal, the rest of its object is unchanged apart from the ??_G COMDAT, and that ??_G is comdat_cmp IDENTICAL to the ??_G row\'s '
                        'HEAD copy (GTHIN.tsv); each thin row\'s ??_G leaf is leafeq-equal. The home\'s ??_G copy is booked at the ??_G row\'s address (NOHOME_BOOK.tsv) so gate step 5 grades it against retail.\n' % (len(gp), len({r['home'] for r in gp})))
    if getattr(a, '_hthin', None):   # --hthin: the homes that proved with all their copy rows
        oks = set(ok); hp_ = [r for r in a._hthin if r['home'].lower() in oks and (r['copy'].lower() in oks or r['edit'].strip().lower() == 'none')]
        with open(os.path.join(out, 'HTHIN.tsv'), 'w') as f:
            f.write('home\tparent\tcopy\tsymbol\tedit\tnew_leaf\tcomdat_cmp_parent_vs_home\n')
            for r in hp_: f.write('\t'.join((r['home'].lower(), r['parent'].lower(), r['copy'].lower(), r['symbol'], r['edit'], r.get('new_leaf', '') or '-',
                                             a._hcmp.get(r['home'].lower(), '-') if r['copy'].lower() == r['parent'].lower() else '-')) + '\n')
        dl = [(h_, par_, ad_, s_) for h_, (par_, d_) in sorted(a._hdebt.items()) if h_ in oks for ad_, s_ in d_]
        if dl:   # the parent TU's NEQ debt the thin home now carries: booked for gate step 5, a T3 line per copy to fix in the parent
            debt_lines(out, 'PK_DEBT.tsv', 'address\tsymbol\temitter\n', ['%s\t%s\t%s\n' % (h_, s_, par_) for h_, par_, ad_, s_ in dl], bool(pkd))
            debt_lines(out, 'T3_ADD.tsv', 'source\taddress\tunit\treason\n', [
                       '%s\t0x%s\tpick-any debt (copy)\t%s: NEQ pick-any copy (retail %s) in the TU of 0x%s, at HEAD already; the Option S thin row 0x%s books it by PK_DEBT (object-identical); fix the copy in 0x%s\n'
                            % (kid, par_.upper(), s_, ad_, par_.upper(), h_.upper(), par_.upper()) for h_, par_, ad_, s_ in dl], bool(pkd))
        if hp_:
            nh = len({r['home'] for r in hp_})
            with open(rd, 'a') as f:
                f.write('\n**Home change, owner rule 3 (2026-12-18), in-place form.** The owner described the header-body form (the body moves to the class '
                        'header as an opt-in and the home becomes an Option S thin row); this kit uses the in-place equivalent the 20-home pilot tested: %d homes '
                        'become Option S thin rows (the 0x004FB310 form, OPTION_S.tsv) of a copy row whose own definition is now `inline`, and %d copy rows mark '
                        'their copy `inline` (or drop it for the class declaration). Per copy row: the leaf is leafeq-equal, the rest of the object is unchanged '
                        'except that copy (strong to pick-any, or gone), pk_all gains no NEQ. The parent emits the symbol as a pick-any COMDAT, comdat_cmp '
                        'IDENTICAL (selection aside) to the HEAD home\'s strong copy (HTHIN.tsv). Each thin home, compiled at its own path with its flags, has '
                        'its leaf leafeq-equal, still defines every other external the HEAD home defined, and no landed row includes it; the copy rows link '
                        'without /FORCE:MULTIPLE with no LNK2005 on the symbol (logs/checks).\n' % (nh, len({r['copy'] for r in hp_})))
    print('build: %d rows proven, %d renames, %d leafeq, %d self respells, %d table lines, %d predicted moves (tracker check: %s), %d lines left'
          % (len(ok), len(renames), len(leafeq), len(selfs), len(tch), len(moves_pred), chk, n_l))

def definer_check(tch, ok, out, B=None, tabset=()):
    """(N4_TOOLS1, N3 S1_01: 0x0041DB84) The delete test above counts census binders: rows whose graded leaf relocates to (X, T). A row
    that only defines the spelling (a same-TU stand-in body that its own leaf does not call) is no binder, so a delete could leave a landed
    definer with no table home, and gate step 3d stopped on it (0x0041CFB2). Each delete is checked here with gate
    step 3d's own census (kit/orphan_check.py), run on the worktree as the build leaves it (the proven edits in place), with only the
    deletes applied to reloc_bindings.tsv and restored after. A delete whose symbol a landed row outside the kit still defines or references
    (not cleared by a nohome booking) is dropped: the line is rewitnessed to the lowest such row when its witness is a kit row, else kept.
    The respell itself stays; DEFINER_KEPT.tsv lists what was kept and why.
    (account B, 2026-12-22; B_OWN_1, ?_Push_heap 0x004CB640) orphan_check.py knows the spelling only. A row that references it for ANOTHER
    address (census B: retail holds T2 at its call) is no witness of (X, T): when every such row does, the delete stands and the table gets
    the line (X, T2) they need; else the new witness is a row that binds T, or one that defines X."""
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
            rs = sorted(orph[NA(c[1])]); tg = collections.defaultdict(set)
            for (x2, t2), ws in (B or {}).items():
                if NA(x2) == NA(c[1]):
                    for q in ws: tg[q.lower()].add((x2, t2.lower()))
            T_ = c[2].lower(); far = [q for q in rs if q[1] == 'references' and tg[q[0].lower()] and T_ not in {t2 for _, t2 in tg[q[0].lower()]}]
            if len(far) == len(rs):
                new.append(c)
                for q in far:
                    for x2, t2 in sorted(tg[q[0].lower()]):
                        if (x2, t2) not in tabset and not per_file(x2) and not any(n[0] == 'add' and n[1:3] == (x2, t2) for n in new + tch):
                            new.append(('add', x2, t2, q[0], 'respell_batch: 0x%s references this spelling for 0x%s, not for 0x%s, whose line goes' % (q[0].upper(), t2.upper(), T_.upper())))
                continue
            w = [q for q in rs if q not in far][0][0]
            kept.append((c[1], c[2], ','.join('%s:%s:%s' % x for x in rs)))
            if c[3].lower() in ok: new.append(('rewitness', c[1], c[2], w, 'respell_batch: 0x%s still %s this spelling (gate step 3d census, N4_TOOLS1); the line stays' % (w.upper(), rs[0][1])))
            continue
        new.append(c)
    with open(os.path.join(out, 'DEFINER_KEPT.tsv'), 'w') as f:
        f.write('symbol\ttarget\tlanded rows (row:use:verdict)\n'); [f.write('\t'.join(k) + '\n') for k in kept]
    print('definer_check: %d deletes, %d kept because a landed row outside the kit still defines or references the spelling' % (len(dels), len(kept)))
    return new

def leafeq_plan(mp, hs, alone=False):
    """(self pair, callee pairs) for the leafeq proof of one row, or (None, calls) when it does not apply. mp: (X, P, line) of the row's
    respelt names; hs: the row's census self at HEAD. A self respell: exactly one self pair. A binder whose class model changes (N1_IDB;
    PLAN4 tools, P4B_STL2 / P4B_R7FIX2): the unchanged self's COMDAT under its call pairs. Callee pairs are not capped (coordinator ruling
    2026-12-18 lifting N1_TOOLS5's two-pair cap: gate step 7d proves every LEAFEQ line, one per pair). alone: a row of NUMBER_SYMBOL.tsv, whose
    unchanged self is compared without any pair too."""
    selfm = [(x, p) for x, p, ln in mp if 'y' in (ln.get('self'), ln.get('fs'))]; calls = [(x, p) for x, p, ln in mp if 'y' not in (ln.get('self'), ln.get('fs'))]
    if not selfm and (calls or alone) and hs and hs not in {x for x, _ in calls}: selfm = [(hs, hs)]
    return (selfm[0] if len(selfm) == 1 else None), calls

def read_model(p):
    """--model lines (first column the row address, a header line and further columns allowed): ({address}, error)"""
    out = set()
    for i, l in enumerate(open(p, encoding='utf-8').read().splitlines()):
        a_ = l.split('\t')[0].strip().lower().replace('0x', '')
        if not l.strip() or l.startswith('#') or (i == 0 and a_ in ('row', 'address')): continue
        if not re.fullmatch(r'[0-9a-f]{8}', a_): return set(), 'line %d: the first column is not an 8-digit address' % (i + 1)
        out.add(a_)
    return out, ''
def definer_units(defs, ok, text):
    """(row, kit row) for each OWNER_DEFINERS.txt row whose source is only the #include of a kit row's file (an EH funclet row, a thin row outside the
    kit): its object is that row's translation unit, so step 7b must not count it as a second definer. Always the direct parent, as the #include
    names it. A row with code of its own, or whose #include names no kit file, gets no line. text: row -> its source"""
    ok = {o.lower() for o in ok}; pairs = ((d, FR.address(FR.included(text(d)))) for d in sorted(defs))
    return {(d, p) for d, p in pairs if p in ok}

def pairless(o, eqd, num, model):
    """may row o be proven although the kit respells nothing in it? A changed header reaches it, NUMBER_SYMBOL.tsv names it, or --model does"""
    return o in eqd or o in num or o in model

def read_pkd(p):
    """--pk-debt lines (address symbol emitter): ([(address, symbol, emitter)], error)"""
    out = []
    for i, l in enumerate(open(p, encoding='utf-8').read().splitlines()):
        if not l.strip() or (i == 0 and l.startswith('address')): continue
        q = l.split('\t')
        if len(q) != 3 or not all(q): return [], 'line %d: want 3 tab-separated fields (address symbol emitter)' % (i + 1)
        a_, s_, e_ = q[0].lower().replace('0x', ''), q[1], q[2].lower().replace('0x', '')
        if not (re.fullmatch(r'[0-9a-f]{8}', a_) and re.fullmatch(r'[0-9a-f]{8}', e_)): return [], 'line %d: address / emitter is not an 8-digit address' % (i + 1)
        if a_ == e_: return [], 'line %d: the emitter is the row itself' % (i + 1)
        out.append((a_, s_, e_))
    return out, ''

def unreferenced_copy(obj, sym):
    """True when sym is a COMDAT the object defines and every relocation to it comes from a section associated (selection 5, followed
    through chains) with sym's own section: its .debug$F record and other associative data, never code or data of another section."""
    sys.path.insert(0, CO); sys.path.insert(0, KT)
    from objeq_rename import coff
    from lmap import assoc
    secs, syms = coff(obj); asc = assoc(obj)
    home = [s['sec'] for s in syms.values() if s['name'] == sym and s['sec'] > 0 and s['cls'] == 2]
    if len(home) != 1: return False
    home = home[0]
    def tied(k):
        seen = set()
        while k in asc and k not in seen:
            seen.add(k); k = asc[k]
            if k == home: return True
        return False
    for k, sec in enumerate(secs, 1):
        if any(syms.get(si, {}).get('name') == sym for _, si, _ in sec['rel']) and k != home and not tied(k): return False
    return True

def emitter_obj(row, O, ent, hdrs):
    """the emitter row's HEAD object (HEAD text at its own path with HEAD's headers; the worktree texts restored); None if it does not compile"""
    ob = os.path.join(O, '%s.pkemit.obj' % row)
    if os.path.exists(ob): return ob
    sp_ = 'rebuild/src/compiled/' + ent[row]['Source']; hb = head_bytes(sp_)
    if hb is None: return None
    cur = open(sp_, 'rb').read(); hnew = {h: open(h, 'rb').read() for h in hdrs}
    try:
        open(sp_, 'wb').write(hb)
        for h in hdrs:
            hh = head_bytes(h)
            if hh is not None: open(h, 'wb').write(hh)   # a header the kit adds has no HEAD text; HEAD's emitter cannot include it
        okc = cc(sp_, ob, ent[row])
    finally:
        open(sp_, 'wb').write(cur)
        for h in hdrs: open(h, 'wb').write(hnew[h])
    return ob if okc else None

def leaf_named(txt, leaf):
    """True when pk_all's `# leaf` line names the leaf that was asked for (its --leaf is a substring; the ?A0x digits follow the build path). For a
    leaf that names no function pk_all falls back to the largest one without an error (account B, 0x0071CF70, 2026-12-22), as gate step 5 checks too."""
    m = re.search(r'^# leaf (\S+)', txt, re.M); an = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
    return not leaf or bool(m and an(leaf) in an(m.group(1)))

def handed_over(p, far, B, wit, P_, rows, L, hand):
    """(account B, 2026-12-22; first case B_SH_PLACEMENT_2, _M_erase of the map<long, CCharString> tree) P is still bound at the addresses FAR. Such an
    address T is no second target when this same build takes P away from it: every row that binds (P, T) at HEAD (census and table witness), and T's
    own row when P is its self, is an edited row of the kit with a line that respells P there. Returns {T: the rows that have to prove}. A T that
    keeps one binder, or has none on record, is not in it and stays a second target. handover_open checks the rows after the proofs."""
    def gives(w, t):
        if w not in rows: return False
        if any(l['owner'] == w and l['X'] == p and l['P'] != p and l['target'] == t for l in L): return True
        return any(old == p and new != p and (x == t or (w == t and P_.get(t + '#self') == p)) for old, new, x in hand.get(w, []))
    out = {}
    for t in far:
        need = set(B.get((p, t), ())) | {w for w in re.split(r'[,\s]+', wit.get((p, t), '')) if re.fullmatch(r'[0-9a-f]{8}', w)}
        if P_.get(t + '#self') == p: need.add(t)
        if need and all(gives(w, t) for w in need): out[t] = need
    return out

def self_contained(obj, sym):
    """'' when SYM is one pick-any COMDAT of the object and nothing outside its section and the sections associated with it (.debug$F, .debug$S) leads
    into that section, else the reason. Counted: a relocation to any symbol of the section (SYM, a label, the section symbol), a weak external whose
    default lies there, a second external name in it, and a linker directive that names SYM."""
    sys.path.insert(0, CO); sys.path.insert(0, KT)
    from objeq_rename import coff
    from lmap import assoc
    secs, syms = coff(obj); asc = assoc(obj); d = open(obj, 'rb').read(); psym = int.from_bytes(d[8:12], 'little')
    home = [s['sec'] for s in syms.values() if s['name'] == sym and s['sec'] > 0 and s['cls'] == 2]
    if len(home) != 1: return 'the object does not define the copy once'
    home = home[0]; sel = 0; into = {i for i, s in syms.items() if s['sec'] == home}
    for i in into:
        s = syms[i]
        if s['cls'] == 3 and s['naux'] == 1 and s['value'] == 0 and s['typ'] == 0: sel = d[psym + 18 * (i + 1) + 14] or sel
        if s['cls'] == 2 and s['name'] != sym: return 'its section holds a second name, ' + s['name'][:80]
    if sel != 2: return 'the copy is not a pick-any COMDAT (selection %d)' % sel
    into |= {i for i, s in syms.items() if s['name'] == sym}
    def tied(k):
        seen = set()
        while k in asc and k not in seen:
            seen.add(k); k = asc[k]
            if k == home: return True
        return False
    for k, sec in enumerate(secs, 1):
        if k != home and not tied(k) and any(si in into for _, si, _ in sec['rel']): return 'section %d (%s) refers to the copy' % (k, sec['name'])
        if sec['name'] == '.drectve' and sym.encode('latin1') in sec['raw']: return 'a linker directive names the copy'
    for i, s in syms.items():
        if s['cls'] == 105 and s['naux'] and int.from_bytes(d[psym + 18 * (i + 1):psym + 18 * (i + 1) + 4], 'little') in into: return 'the weak external %s stands for the copy' % s['name'][:80]
    return ''

def retired_copy(o, sym, t, mp, obj, B, wit, P_, rows, L, hand):
    """(account B, 2026-12-23; first case ~list<CThingMarker *> in 0x005FBD90) The pick-any copy SYM of row o differs from the function at T, the address
    pk_all reads for its name. (the rows that have to prove, '') when the name loses T in this kit and nothing uses the copy: (1) the row respells
    SYM at T, or it has no line for SYM at all (first case ~map<CDefString, long> in 0x004E0A1F: the row expands the function and never bound it; a row
    that gives (SYM, T) itself is a giver under (2) and needs its line there); (2) every row that gives (SYM, T) at HEAD, by census, by table witness or
    as T's own self, respells it in this kit (handed_over), so that no landed row outside the kit binds SYM at T; (3) nothing refers to the copy
    (self_contained). Else (None, the reason). retired_open checks the table lines after the proofs."""
    own = [(p, ln) for x, p, ln in mp if x == sym]
    if own and not any(p != sym and ln.get('target') == t and not ln.get('maponly') for p, ln in own): return None, 'this row does not respell the name at that address'
    need = handed_over(sym, {t}, B, wit, P_, rows, L, hand).get(t)
    if not need: return None, 'a row that this kit does not respell gives the name that address too'
    if o in need and not own: return None, 'this row does not respell the name at that address'
    why = self_contained(obj, sym)
    return (None, why) if why else (need, '')

def retired_open(retc, ok, tabset=None, tch=()):
    """The skipped copies (row, name, T, rows) of the proven rows whose name keeps T after all: a row that gives it did not prove, or (TABSET given)
    the table keeps the line (name, T) because the kit has no delete for it. Any reason stops the build."""
    ok = set(ok); out = []
    for o, s, t, need in retc:
        if o not in ok: continue
        miss = sorted(set(need) - ok)
        if miss: out.append('%s of row %s at %s: %s did not prove' % (s[:60], o, t, ','.join(miss)))
        elif tabset is not None and (s, t) in tabset and not any(c[0] == 'delete' and c[1] == s and c[2] == t for c in tch):
            out.append('%s of row %s at %s: the table line stays' % (s[:60], o, t))
    return out

def retired_text(d):
    return '0x%s keeps an unused pick-any copy of `%s`. It differs from 0x%s, the address the name had until this kit; nothing refers to the copy, and this kit takes the name from that address.' % (d[0].upper(), d[1], d[2].upper())

def static_self(o, x, p, ln, hself, syms):
    """(account B, 2026-12-22; first case 0x00C5C130, sal_levelToGain, which 0x00C54AE0 has too) True when the pair (x, p) is row o's own self at HEAD
    (HSELF, at the row's own address) and every symbol named p in the row's new object (SYMS, objsyms) is a file static with a body: storage class 3
    in a section. One external, weak or undefined entry of that name, or none at all, is False."""
    if ln.get('self') != 'y' or not hself or x != hself or ln['target'] != o: return False
    e = [s for s in syms.values() if s['name'] == p]
    return bool(e) and all(s['cls'] == 3 and s['sec'] > 0 for s in e)

def static_callee(p, target, obj, syms, tgt_of):
    """(asked by account C, 2026-12-29; first case C_NTEXT_10: mapping0.c, res0.c and floor1.c of libvorbis have a `static int ilog` each) True when the
    name p, bound at another address too, is the row's own copy of the function at TARGET: every symbol named p in the row's new object (SYMS) is a file static
    with a body, as in static_self, and that body is Fable.exe's at TARGET: every byte outside the relocated fields, and each relocated field leads to an
    address that its symbol has in the tables (TGT_OF: symbol -> addresses). No Fable.exe, a second body, a symbol without a line: False."""
    e = [s for s in syms.values() if s['name'] == p]
    if len(e) != 1 or e[0]['cls'] != 3 or e[0]['sec'] <= 0 or not re.fullmatch(r'[0-9a-f]{8}', target or ''): return False
    if CO not in sys.path: sys.path.insert(0, CO)
    import inretail as IR
    try: text = IR.load_exe()
    except OSError: return False
    f = [(code, rel) for nm, code, rel in IR.functions(obj, p) if nm == p]
    if len(f) != 1 or not f[0][0]: return False
    code, rel = f[0]; at = int(target, 16)
    here = next((sec[at - va:at - va + len(code)] for va, sec in text if va <= at < va + len(sec)), b'')
    field = {x for off, _, _ in rel for x in range(off, off + 4)}
    if len(here) != len(code) or any(here[i] != code[i] for i in range(len(code)) if i not in field): return False
    for off, typ, name in rel:
        if off + 4 > len(code) or typ not in (6, 0x14): return False   # IMAGE_REL_I386_DIR32, REL32
        to = int.from_bytes(here[off:off + 4], 'little') - int.from_bytes(code[off:off + 4], 'little') + (at + off + 4 if typ == 0x14 else 0)
        if '%08x' % (to & 0xffffffff) not in tgt_of.get(name, ()): return False
    return True

def handover_open(vac, ok, tabset=None, tch=()):
    """The hand-overs (taker, P, T, rows) of the proven takers that did not come about: a row at the old address did not prove, or (TABSET given) the
    table keeps the line (P, T) because the kit has no delete for it. Any reason stops the build: the name would have two addresses."""
    ok = set(ok); out = []
    for o, p, t, need in vac:
        if o not in ok: continue
        miss = sorted(set(need) - ok)
        if miss: out.append('%s takes %s from %s, but %s did not prove' % (o, p[:60], t, ','.join(miss)))
        elif tabset is not None and (p, t) in tabset and not any(c[0] == 'delete' and c[1] == p and c[2] == t for c in tch):
            out.append('%s takes %s from %s, but its table line there stays' % (o, p[:60], t))
    return out

def debt_lines(out, name, header, lines, more):
    """write one of the debt tables; more: this build has written it already (--pk-debt and --hthin in one kit), so add the lines that are not in it
    (account C, 2026-12-23: C_ENGNAMES_1 lost its --pk-debt lines here without a message). A table of an earlier build is never added to."""
    p = os.path.join(out, name); had = open(p, encoding='utf-8').read() if more else header
    had += ''.join(l for l in dict.fromkeys(lines) if l not in had.splitlines(True))
    with open(p, 'w', encoding='utf-8') as f: f.write(had)

def pk_debt_check(o, sym, new_obj, new_src, emitter, ent, emit_obj):
    """'' when the gained copy sym of row o may be booked as debt against emitter (coordinator ruling 2026-12-18), else the reason"""
    if not emitter: return 'no --pk-debt line for this copy'
    if emitter == o: return 'the emitter is the row itself'
    if emitter not in ent: return 'emitter %s is not a catalog row' % emitter
    if not unreferenced_copy(new_obj, sym): return 'the copy is referenced from outside its own .debug$F / associative sections'
    if not re.search(r'^\s*//\s*Pick-any:.*' + re.escape(sym), new_src, re.M): return 'the row source has no // Pick-any: note naming the copy'
    eo = emit_obj(emitter)
    if not eo: return 'the emitter %s HEAD text does not compile' % emitter
    r = sh(['python3', os.path.join(KT, 'comdat_cmp.py'), sym, new_obj, eo])
    if r.returncode != 0: return 'not comdat_cmp IDENTICAL to emitter %s\'s copy' % emitter
    return ''

def residual_ok(tch, ent, files, P_, left, L, renamed=(), respelt=None):
    """land_check 3b greps `Class::member` of every deleted symbol in landed sources and tests outside the kit. A hit is answered (RESIDUAL_OK)
    only when its row's census pairs at HEAD prove it does not bind (X, T), or it is a test (tests are not landed objects); a hit in a row with no
    census entry, or one that binds (X, T), keeps the table line (the delete is dropped and its address stays unmoved).
    respelt: {(X, T): the proven rows of this kit whose binding of X at T is respelt}. Such a row binds X at HEAD only, so its text is no reason to keep
    the line, whether its own file is staged or not (first case C_STATICS_2, 0x013D2834: 0x006CE670 and 0x00A47D10 change through a shared header, their
    files are not staged, and the delete of the list was dropped without a word). A delete that is dropped is printed."""
    mine = {f[0] for f in files}; src2a = {'rebuild/src/compiled/' + kv['Source']: a for a, kv in ent.items()}
    keep, rok = [], []
    for c in list(tch) + [('renamed', x, tg) for x, tg in renamed]:
        if c[0] not in ('delete', 'renamed'): keep.append(c); continue
        x, tg = c[1], c[2]
        dm = sh(['llvm-undname', x]).stdout.strip().splitlines()
        m = (re.search(r'(\w+)::(~?\w+)\(', dm[-1]) or re.search(r'(\w+)::(\w+)$', dm[-1])) if dm else None
        pat = r'\b%s::%s\b' % (m.group(1), m.group(2)) if m else re.escape(x)
        hits = [h for h in sh(['grep', '-rlE', pat, 'rebuild/src/compiled', 'rebuild/tests']).stdout.split() if h not in mine]
        own = {h for h in hits if src2a.get(h) in (respelt or {}).get((x, tg), ())}   # rows of this kit without a staged file
        bad = [h for h in hits if h.startswith('rebuild/src/') and h not in own and (src2a.get(h) is None or src2a[h] + '#self' not in P_ or (x, tg) in {tuple(q) for q in P_.get(src2a[h], [])})]
        if bad:
            if c[0] == 'delete': print('residual_ok: DELETE LEFT OUT %s @ %s: %d landed rows outside the kit hold `%s` and bind it or have no census pairs: %s' % (x, tg, len(bad), pat, ' '.join(bad[:5])))
            for ln in L:
                if ln['X'] == x and ln['target'] == tg: left.append((ln, 'residual text hit with no census proof (%s): table line kept' % bad[0]))
            continue
        if c[0] == 'delete': keep.append(c)
        if hits:
            nr = sum(h.startswith('rebuild/src/') and h not in own for h in hits)
            rok.append((x, 'respell_batch: the text census greps `%s::%s`, which also matches %d other landed rows and %d tests; the object census (census '
                        'cache pairs at HEAD) shows none of those rows binds this spelling at 0x%s' % (m.group(1) if m else '?', m.group(2) if m else '?', nr, len(hits) - nr - len(own), tg.upper())
                        + ('; %d more hits are rows of this kit without a staged file, whose binding is respelt: %s' % (len(own), ' '.join(sorted(src2a[h] for h in own))) if own else '')))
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
    ap.add_argument('--local-gate', action='store_true'); ap.add_argument('--headers', action='store_true'); ap.add_argument('--model', default=''); ap.add_argument('--decl', default=''); ap.add_argument('--gthin', default=''); ap.add_argument('--hthin', default=''); ap.add_argument('--pickany', action='store_true'); ap.add_argument('--pk-debt', default=''); ap.add_argument('--harmless', default=''); ap.add_argument('--cache', default=os.path.join(S, 'census', 'cache'))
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
