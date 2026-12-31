#!/usr/bin/env python3
"""strongdef_check.py KIT OUT ROWS... (tools02 G1, step 6b of kit/land_check.sh): the cheap LNK2005 pre-check before the full link.

For each row object of the kit (OUT/lv/<a>/<a>.obj; owners also have their HEAD object OUT/own_head/<a>.obj), list the external symbols it
DEFINES and intersect them with the selves of the other landed rows (rebuild/oracles/self_symbols.tsv). Only the rows hit are compiled (catalog
flags, OUT/sd/), and a hit is a clash when the two definitions cannot coexist in one link: at least one of them is a strong (non-COMDAT)
definition (a plain section, or a COMDAT of selection 1, no duplicates). A clash the owner's HEAD object already had, or that an Option S thin
row's landed parent unit carries, is HEAD's debt; a clash with a row the kit lists in DEFINERS.txt / OWNER_DEFINERS.txt is left to the full
link of step 7 / 7b, which compares it with the definers' own link (PLAN3 section 8's ConvertVector / C3DAnimationInterpolator debts read so
in r20). Any other clash, with a landed owner the kit did not declare, stops the run before step 7. (tools02f, S2_SUBDEF-4) A NEW pick-any copy
(the row's HEAD object lacked it) of a symbol whose home defines it NODUPLICATES stops even with the home declared: the VC7.1 link gives
LNK2005 for it, and when HEAD's link already lists that symbol the symbol-only link comparison did not show the extra copy. The EXTRA_RULES
exception: the copy is comdat_cmp IDENTICAL to the home's and the home is in the kit's HOME_FIX_NEXT.txt (its selection fix is the next kit).
Rows of the kit itself, and an Option S thin row's parent (the same translation unit), are not compared with each other.
Origin: giving a local class its RTTI name exposed a constructor that retail inlines while a landed owner defines it strongly out of line
(0x00848DB0 CModeSleepBed against 0x0084B7C0, S2_01).

(tools02d, S2_CST-2) The other direction: a NEW self of the kit (a SELF_SYMBOLS.tsv line whose (address, symbol) HEAD's self_symbols.tsv
lacks) against every landed object that may define that symbol. The candidates are the row's binders: the census callers of its address
(the per-row census cache, $CENSUS_CACHE, default $S/census/cache), the rows reloc_bindings.tsv lists at that address, and the kit's own
objects. A landed candidate is compiled (catalog flags) only when its source, or a header it can include, names the function (its method
name; the class name for a constructor, destructor or operator=). When the home object and a candidate both define the new self:
one side strong is a sure LNK2005 and stops the run (CLASH); both pick-any, the two COMDATs are compared (comdat_cmp.py): IDENTICAL passes
(SAME), DIFFERENT stops unless the copy is unreferenced in its object (no relocation to it outside its own section and .debug$
records), a `pick-any debt (copy)` line (the kit's T3_ADD.tsv or the landed T3_PORT_QUEUE.tsv) books the candidate as an emitter of
that home, and the home precedes it in the catalog's link order (DEBT; EXTRA_RULES, the caller-copy rule). Candidates also include
every catalog row the census has not read; a landed candidate is compiled only when its translation unit names the function and its
class. --selves FILE screens selves already landed (the retro screen); --wide adds every row that names them.
(N4_TOOLS3, N1_MZB) The candidates also include every landed object that defines the new self, measured by gate step 3d's census
(orphan_check.py --symbols over the shared orphan cache): a unit that emits the self as a pick-any copy from its own `??_G` or vftable is
no caller of the address (the 8 Maze parents' `??1CAIStateGroup_MazeBase@@UAE@XZ`). STRONGDEF_NO_DEFINERS=1 turns that census off. Origin: 0x00560D00 defines the PDB spelling of 0x0055FB80's self strongly (K07).

(2026-12-22) DIFFCOPY_REF.tsv of the kit (home row symbol reason; after the coordinator's review): a DIFFERENT pick-any copy that the code of an
outside landed row refers to. It is not excused by the line: the copy goes through the HEAD check below and passes only if the row's object has the
identical copy under this same name at HEAD, so the kit adds none; a new or changed one still stops. Origin: 0x0041E6D3 and the homes 0x0042B636,
0x0042B677 (list<T>::size): a landed home lets the cut link (link_first/gen/gen_cut.py) drop the differing copy.

(coordinator, 2026-12-31, C_ONE_06D) A selection change is often in a row that is not the symbol's home: 0x00675E20 held strong copies of three
CPersistContext::Transfer instances, whose homes are 0x00431020, 0x00431102 and 0x0043314A. The pair of such a row and the symbol's real home is read
with the real home as the home (true_homes): the row's copy must be unreferenced in the row's object, booked as debt of that home, and the home first in
the catalog's order. Before, the home was read as the copy of the row and stopped on its own reference to itself. Every other pair is read as before."""
import csv, os, re, struct, subprocess, sys
CO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, CO); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objeq_rename import coff
COMDAT = 0x1000
av = sys.argv[1:]; selves_file = None; wide = '--wide' in av
if '--selves' in av: i = av.index('--selves'); selves_file = av[i + 1]; del av[i:i + 2]
av = [x for x in av if x != '--wide']
kit, out, rows = av[0], av[1], [a.lower() for a in av[2:]]
def catalog():
    ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if 'Address' in kv: ent[kv['Address'].lower()] = kv
    return ent
def selections(path):
    """{section number: COMDAT selection} from the section symbols' aux records (1 = no duplicates, 2 = any, ...)"""
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, _, _ = struct.unpack_from('<HHIIIHH', d, 0); out = {}; i = 0
    while i < nsym:
        o = symp + i * 18; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if cls == 3 and naux == 1 and val == 0 and sec > 0:
            out.setdefault(sec, d[o + 18 + 14])   # aux: length 4, relocs 2, lines 2, checksum 4, number 2, selection 1
        i += 1 + naux
    return out
def defs(path):
    """{symbol: 'strong' | 'pickany'}: a definition in a plain section, or in a COMDAT whose selection is 1 (no duplicates: VC7.1 puts every
    out-of-line function in one), is strong; a COMDAT of any other selection (2 any, an inline or template instance) is pick-any"""
    secs, syms = coff(path); sel = selections(path); d = {}
    for s in syms.values():
        if s['sec'] > 0 and s['cls'] == 2 and not s['name'].startswith(('$', '.')):
            c = secs[s['sec'] - 1]['ch'] & COMDAT
            d[s['name']] = 'pickany' if (c and sel.get(s['sec'], 2) != 1) else 'strong'
    return d
selfof = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2 and q[1] and q[2] in ('MATCH', 'RELOCATION_MATCH'): selfof.setdefault(q[1], set()).add(q[0].lower())
par = {}
p = os.path.join(kit, 'OPTION_S.tsv')
if os.path.exists(p):
    for r in csv.DictReader(open(p), delimiter='\t'): par[r['thin'].lower()] = r['parent'].lower()
kitrows = set(rows) | set(par.values())
linked = set()
for fn in ('DEFINERS.txt', 'OWNER_DEFINERS.txt'):
    p = os.path.join(kit, fn)
    if os.path.exists(p): linked |= {x.lower() for x in open(p).read().split()}
newrows = set()
p = os.path.join(kit, 'NEW_ROWS.tsv')
if os.path.exists(p): newrows = {l.split('\t')[0].lower() for l in open(p).read().splitlines()[1:] if l.strip()}
ent = catalog(); os.makedirs(os.path.join(out, 'sd'), exist_ok=True)
# (tools02e) translation units from the tree: a row whose source only includes another row's source (an Option S thin row, an EH
# funclet row) is compiled as that row's unit, and the build links one object for it; the kit's OPTION_S.tsv adds its own pairs
THIN = re.compile(r'^\s*#\s*include\s*"\.\./src/compiled/([^"]+)"\s*$')
bysrc = {}
for x, kv in ent.items(): bysrc.setdefault(kv.get('Source', '-'), x)
unitof = {}; leafself = {}; haveself = set().union(*selfof.values()) if selfof else set()
for x, kv in ent.items():
    try: s = open('rebuild/src/compiled/' + kv.get('Source', '-'), encoding='utf-8', errors='replace').read()
    except OSError: continue
    m = re.search(r'^// Leaf:\s*([?@_]\S+)', s, re.M)   # (tools02f, S2_SUBDEF-4) a landed row's Leaf is its self even with no self_symbols line; (account B, 2026-12-22) C and __fastcall names too (`_Forward`, `@VecDelDtor@12`), not the static `_$E1`
    if m and ('@' in m.group(1) or m.group(1)[0] == '_') and not m.group(1).startswith('_$') and x not in haveself: leafself.setdefault(m.group(1), set()).add(x)
    code = [l for l in re.sub(r'/\*.*?\*/', '', s, flags=re.S).splitlines() if l.strip() and not l.strip().startswith('//')]
    if code and len(code) == 1 and THIN.match(code[0]) and THIN.match(code[0]).group(1) in bysrc: unitof[x] = bysrc[THIN.match(code[0]).group(1)]
for t_, p_ in par.items(): unitof[t_] = p_
for k_, v_ in leafself.items(): selfof.setdefault(k_, set()).update(v_)   # rows with no graded self line (0x008C3510 / 0x008F00F0 had none)
def U(x):   # the row whose object holds x, through every step (account B, 2026-12-23): a funclet row includes its parent's file, and the parent can be a thin row itself
    seen = {x}
    while x in unitof and unitof[x] not in seen: x = unitof[x]; seen.add(x)
    return x
AN = re.compile(r'\?A0x[0-9a-f]{8}'); NA = lambda s: AN.sub('?A0x', s)
cache = {}
def other_defs(x):
    if x not in cache:
        o = os.path.join(out, 'sd', x + '.obj'); kv = ent.get(x)
        if kv and not os.path.exists(o):
            fl = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
            subprocess.run(['python3', '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', 'rebuild/src/compiled/' + kv['Source'], o] + fl, capture_output=True)
        cache[x] = defs(o) if os.path.exists(o) else None
    return cache[x]
stops, debt, inlink, checked = [], [], [], 0
# (2026-12-22) GATE_JOBS (default 3): the compiles and comdat_cmp runs that the loops below ask for are made ahead in parallel. The loops are unchanged:
# they read the memo and compute whatever it lacks.
JOBS = max(1, int(os.environ.get('GATE_JOBS', '3'))); cmpmemo = {}
def ahead(fn, xs):
    xs = sorted(xs)
    if JOBS > 1 and len(xs) > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(JOBS) as ex: list(ex.map(fn, xs))
def cmpself(k):   # k = (symbol, home object, object): comdat_cmp's result
    if k not in cmpmemo: cmpmemo[k] = subprocess.run(['python3', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'comdat_cmp.py')] + list(k), capture_output=True, text=True)
    return cmpmemo[k]
def rowhits():
    hit = set()
    for a in rows:
        o = os.path.join(out, 'lv', a[:2], a[2:4], a, a + '.obj')
        if os.path.exists(o): hit |= {x for sym in defs(o) for x in selfof.get(sym, set()) - kitrows - {a, par.get(a, '')} if U(x) != U(a)}
    return hit
ahead(other_defs, rowhits())
# (tools02f, S2_SUBDEF-4; EXTRA_RULES "A caller copy identical to a NODUPLICATES home") HOME_FIX_NEXT.txt: the home addresses whose
# selection fix is this agent's very next kit. A new pick-any copy identical to such a home's NODUPLICATES copy is booked (NEXTFIX) instead
# of stopping, and its symbol is written to OUT/NEXTFIX_SYMBOLS.txt so the links of steps 7 / 7b excuse that symbol's gained definers.
homefix = set(); nextfix = []; nextsyms = set()
p = os.path.join(kit, 'HOME_FIX_NEXT.txt')
if os.path.exists(p): homefix = {x.lower().replace('0x', '').zfill(8) for x in open(p).read().split()}
for a in rows:
    o = os.path.join(out, 'lv', a[:2], a[2:4], a, a + '.obj')
    if not os.path.exists(o): print('no object', a); sys.exit(1)
    d = defs(o); h = os.path.join(out, 'own_head', a + '.obj'); hd = defs(h) if os.path.exists(h) else {}
    for sym, kind in sorted(d.items()):
        for x in sorted(x for x in selfof.get(sym, set()) - kitrows - {a, par.get(a, '')} if U(x) != U(a)):   # (tools02e) one unit, one object
            checked += 1; od = other_defs(x)
            if od is None: stops.append('%s: %s is the self of 0x%s, which does not compile here' % (a, sym[:90], x.upper())); continue
            k2 = od.get(sym)
            if not k2 or (kind == 'pickany' and k2 == 'pickany'): continue
            line = '%s (%s) v 0x%s (%s): %s' % (a, kind, x.upper(), k2, sym[:110])
            if sym in hd and not (hd[sym] == 'pickany' and k2 == 'pickany'): debt.append(line)          # the owner's HEAD object had it
            elif a in par and par[a] not in newrows and par[a] not in rows: debt.append(line + ' [the landed parent unit 0x%s carries it]' % par[a].upper())
            elif kind == 'pickany' and k2 == 'strong':   # (tools02f, S2_SUBDEF-4) a new pick-any copy of a NODUPLICATES home's self
                r = subprocess.run(['python3', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'comdat_cmp.py'), sym, os.path.join(out, 'sd', x + '.obj'), o], capture_output=True, text=True)
                open(os.path.join(out, 'COMDAT_CMP_home_%s_%s.txt' % (x, a)), 'w').write(r.stdout + r.stderr)
                fl = {l.split('\t')[0]: l.split('\t')[-1] for l in r.stdout.splitlines() if '\t' in l}
                ident = all(fl.get(k) == 'same' for k in ('size', 'bytes', 'relocs'))   # the ruling: bytes and relocation names (the selection differs by definition)
                if ident and x in homefix:
                    nextfix.append(line + ' [identical to the NODUPLICATES home; its selection fix is the next kit (HOME_FIX_NEXT.txt)]'); nextsyms.add(sym)
                else:
                    stops.append(line + ' [tools02f, S2_SUBDEF-4: the home 0x%s emits it NODUPLICATES (selection 1 or a plain section), so a new pick-any copy is an LNK2005 even when the link already lists the symbol; %s]'
                                 % (x.upper(), 'identical, but the home is not in HOME_FIX_NEXT.txt' if ident else 'and the copy is not comdat_cmp identical to the home'))
            elif x in linked: inlink.append(line)                                                        # step 7 / 7b link with 0x<x>
            else: stops.append(line)
# ---- (tools02d, S2_CST-2) each new self of the kit against the landed objects that may define it.
#      --selves FILE (address<TAB>symbol lines) gives the selves instead (the retro screen of selves already landed: the home object is
#      compiled from the tree); --wide adds every catalog row whose source or headers name the function to the candidates
def headself():
    r = subprocess.run(['git', 'show', 'HEAD:rebuild/oracles/self_symbols.tsv'], capture_output=True, text=True, errors='replace')
    return {tuple(l.split('\t')[:2]) for l in r.stdout.splitlines()[1:] if l.count('\t') >= 1}
newself = []
if selves_file:
    for l in open(selves_file, encoding='utf-8', errors='replace').read().splitlines():
        q = l.split('\t')
        if len(q) > 1 and re.fullmatch(r'[0-9a-fA-F]{8}', q[0]) and q[1]: newself.append((q[0].lower(), q[1]))
else:
    p = os.path.join(kit, 'SELF_SYMBOLS.tsv')
    if os.path.exists(p):
        hs = headself()
        # (account B, 2026-12-22) every added line counts, also one whose address is no row of the kit (a self-line kit has no owner lines):
        # its home is a landed object, compiled from the tree below
        for l in open(p, encoding='utf-8', errors='replace').read().splitlines():   # no header line (a kit's SELF_SYMBOLS.tsv)
            q = l.split('\t')
            if len(q) > 1 and q[1] and re.fullmatch(r'[0-9a-fA-F]{8}', q[0]) and (q[0].lower(), q[1]) not in hs: newself.append((q[0].lower(), q[1]))
# (tools02g, S2_SELFIX) a selection change: a symbol an owner's HEAD object defined NODUPLICATES (selection 1, or a plain section) that its
# new object defines pick-any. The landed pick-any copies that used to be a loud LNK2005 against it would now be folded silently, so each
# one is compared as for a new self: comdat_cmp IDENTICAL passes, DIFFERENT stops unless it is unreferenced, booked as T3 pick-any debt and
# linked after the home (the caller-copy rule). S2_SELFIX passed `6b 0 clashes` with 10 DIFFERENT copies of its homes' instances.
selchg = set()
if not selves_file:
    for a in rows:
        h_ = os.path.join(out, 'own_head', a + '.obj'); o_ = os.path.join(out, 'lv', a[:2], a[2:4], a, a + '.obj')
        if not (os.path.exists(h_) and os.path.exists(o_)): continue
        hd0, nd0 = defs(h_), defs(o_)
        for s_, k_ in sorted(nd0.items()):
            if k_ == 'pickany' and hd0.get(s_) == 'strong' and (a, s_) not in newself: newself.append((a, s_)); selchg.add((a, s_))
kitself = {}
p = os.path.join(kit, 'SELF_SYMBOLS.tsv')
if os.path.exists(p):
    for l in open(p, encoding='utf-8', errors='replace').read().splitlines():
        q = l.split('\t')
        if len(q) > 1 and q[1] and re.fullmatch(r'[0-9a-fA-F]{8}', q[0]): kitself.setdefault(q[1], set()).add(q[0].lower())
def true_homes(a, sym):
    """the rows of other units whose self `sym` is, when no row of a's own unit has it as self; empty when a is the home or nobody is"""
    hs = selfof.get(sym, set()) | kitself.get(sym, set())
    return set() if any(U(h) == U(a) for h in hs) else hs
def tokens(sym):
    """the identifiers a translation unit must name to define sym: the class for ??0 / ??1 / ??4 / ??_G / ??_E / ??_7, else the function's
    own name and its innermost class (a template class by its template name); [] when the spelling is not read (no filter)"""
    m = re.match(r'\?\?(?:0|1|4|_G|_E|_7)(?:\?\$)?(\w+)@', sym)
    if m: return [m.group(1)]
    m = re.match(r'\?(\w+)@(?:\?\$)?(\w+)@', sym)
    if m: return [m.group(1), m.group(2)]
    m = re.match(r'\?(\w+)@@', sym) or re.match(r'\?\?\$(\w+)@', sym)
    return [m.group(1)] if m else []
bysrc = {}
for x, kv in ent.items(): bysrc.setdefault('rebuild/src/compiled/' + kv.get('Source', '-'), set()).add(x)
import namers as NM
namers = NM.Namers(bysrc)   # the rows whose source names a token, or includes a header that names it (namers.py; one pass over the tree)
census = os.environ.get('CENSUS_CACHE') or os.path.join(os.environ.get('S', ''), 'census', 'cache')
callers = {}; uncached = set()
if newself:
    tg = sorted({a for a, _ in newself})
    if not os.path.isdir(census):
        if os.environ.get('STRONGDEF_NO_CENSUS') != '1': print('strong-definition pre-check: no census cache at %s (set CENSUS_CACHE, or STRONGDEF_NO_CENSUS=1 to use reloc_bindings.tsv only)' % census); sys.exit(1)
        uncached = set(ent)
    else:
        r = subprocess.run(['grep', '-rlP', '\t(%s)$' % '|'.join(tg), census], capture_output=True, text=True).stdout.split()
        for fp in r:
            x = os.path.basename(fp).split('.')[0].lower()
            for l in open(fp, encoding='utf-8', errors='replace').read().splitlines()[1:]:
                q = l.split('\t')
                if len(q) > 1 and q[1].lower() in tg: callers.setdefault(q[1].lower(), set()).add(x)
        uncached = set(ent) - {n.split('.')[0].lower() for n in os.listdir(census)}   # rows the census never read: candidates too
    for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 2 and q[1].lower() in tg: callers.setdefault(q[1].lower(), set()).add(q[2].lower())
# (N4_TOOLS3, N1_MZB) every landed object that DEFINES a new self, read with gate step 3d's machinery (orphan_check.py --symbols: the rows
# whose translation unit names the symbol's tokens, their symbol lists from the shared orphan cache or a compile at catalog flags). The
# binder list above holds only callers; a pick-any copy a unit emits from its own `??_G` / vftable (the 8 Maze parents' copies of
# `??1CAIStateGroup_MazeBase@@UAE@XZ`, N1_MZB: 0 candidates read) is no caller, and land_check does not pass --wide.
# STRONGDEF_NO_DEFINERS=1 turns it off (the test's control).
namers.prime([t_ for _, y in newself for t_ in tokens(y)])
defsby = {}
if newself and os.environ.get('STRONGDEF_NO_DEFINERS') != '1':
    sf = os.path.join(out, 'NEWSELF_SYMBOLS.txt'); od = os.path.join(out, 'newself_definers'); os.makedirs(od, exist_ok=True)
    open(sf, 'w').write(''.join(x + '\n' for x in sorted({y for _, y in newself})))
    r = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'orphan_check.py'), '--symbols', sf, kit, od, '-', '-']
                       + sorted(rows), capture_output=True, text=True)
    open(os.path.join(out, 'NEWSELF_DEFINERS.log'), 'w').write(r.stdout + r.stderr)
    p = os.path.join(od, 'ORPHANS.tsv')
    if r.returncode != 0 or not os.path.exists(p): print('strong-definition pre-check: the new-self definer census failed (%s)' % os.path.join(out, 'NEWSELF_DEFINERS.log')); sys.exit(1)
    for l in open(p, encoding='utf-8').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 3 and q[2] == 'defines': defsby.setdefault(q[0], set()).add(q[1].lower())
    print('new-self definers (N4_TOOLS3): %d landed objects outside the kit define %d of the %d new selves (orphan cache census)'
          % (len(set().union(*defsby.values())) if defsby else 0, len(defsby), len({y for _, y in newself})))
t3emit = {}
for p in (os.path.join(kit, 'T3_ADD.tsv'), 'rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'):   # this kit's bookings and the landed queue
    if not os.path.exists(p): continue
    for l in open(p, encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 3 and q[2] == 'pick-any debt (copy)':
            m = re.search(r'emitted by \d+ row\(s\): ([0-9a-f ]+)', q[3])
            t3emit.setdefault(q[1].lower().replace('0x', '').zfill(8), set()).update(m.group(1).split() if m else [])
def refs(path, want, code_only=False):
    """the sections (by name, number) whose relocations name `want`, other than the section that defines it and .debug$ sections
    ((N4_TOOLS3) code_only: only sections with IMAGE_SCN_CNT_CODE, so a vftable's data reference does not count)"""
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0': off = struct.unpack_from('<I', r, 4)[0]; return d[strt + off:d.index(b'\0', strt + off)].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    names = {}; home = None; i = 0
    while i < nsym:
        o = symp + i * 18; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); n = nm(o); names[i] = n
        if n == want and sec > 0 and cls == 2: home = sec
        i += 1 + naux
    hits = []
    for k in range(nsec):
        s = struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40); sn = s[0].rstrip(b'\0').decode('latin1')
        if k + 1 == home or sn.startswith('.debug$') or (code_only and not s[9] & 0x20): continue
        for j in range(s[7]):
            va, si, ty = struct.unpack_from('<IIH', d, s[5] + 10 * j)
            if names.get(si) == want: hits.append((sn, k + 1)); break
    return hits
def cand_of(a, sym):   # the landed and kit objects read against the new self `sym` of `a`, and those only the definer census found
    if (a, sym) in candmemo: return candmemo[a, sym]
    unit = {a, par.get(a, '')} | {t for t, pp in par.items() if pp in (a, par.get(a))} | {x for x in ent if U(x) == U(a)}
    toks = tokens(sym); nm = set.intersection(*[namers(k) for k in toks]) if toks else None
    land = callers.get(a, set()) | uncached | (nm if wide and nm is not None else set())
    if nm is not None and os.environ.get('STRONGDEF_NO_FILTER') != '1': land &= nm   # a landed object that defines it names it (the test's control turns the filter off)
    measured = defsby.get(NA(sym), set()) - land - set(rows)           # (N4_TOOLS3) found only by the definer census
    cand = (land | set(rows) | measured) - unit                        # measured definers pass the name filter
    candmemo[a, sym] = (measured, cand); return candmemo[a, sym]
candmemo = {}
def homeobj(a, sym):   # (the home's object, its kind there) when the loop below compares copies with it, else None
    ho = os.path.join(out, 'lv', a[:2], a[2:4], a, a + '.obj')
    if not os.path.exists(ho) or AN.search(sym): return None
    hd_ = defs(ho); hk = hd_.get(sym) or next((k for s_, k in hd_.items() if NA(s_) == NA(sym)), None)
    return (ho, hk) if hk else None
if JOBS > 1:
    hm = {(a, s_): homeobj(a, s_) for a, s_ in newself}; hm = {k: v for k, v in hm.items() if v}
    ahead(other_defs, {x for k in hm for x in cand_of(*k)[1] if x not in rows})
    want = set()
    for (a, s_), (ho, hk) in hm.items():
        for x in cand_of(a, s_)[1]:
            o = os.path.join(out, 'lv', x[:2], x[2:4], x, x + '.obj') if x in rows else os.path.join(out, 'sd', x + '.obj')
            if hk == 'pickany' and os.path.exists(o) and (defs(o) if x in rows else other_defs(x) or {}).get(s_) == 'pickany': want.add((s_, ho, o))
    ahead(cmpself, want)
order = None
same, sdebt, nchk, ncomp, noself, nocomp, anon = [], [], 0, 0, [], [], []
refok = {tuple(l.split('\t')[:3]) for l in open(os.path.join(kit, 'DIFFCOPY_REF.tsv'), encoding='utf-8').read().splitlines()[1:]} if os.path.exists(os.path.join(kit, 'DIFFCOPY_REF.tsv')) else set()
pre, outside = [], []   # (N4_TOOLS3) unreferenced DIFFERENT outside copies: pending the HEAD compile; then listed (pre-existing)
for a, sym in newself:
    ho = os.path.join(out, 'lv', a[:2], a[2:4], a, a + '.obj')
    if not os.path.exists(ho):                                                # --selves: the landed home, compiled from the tree
        if other_defs(a) is None: nocomp.append(a); continue
        ho = os.path.join(out, 'sd', a + '.obj')
    hd_ = defs(ho); hk = hd_.get(sym) or next((k for s_, k in hd_.items() if NA(s_) == NA(sym)), None)   # (tools02e) ?A0x hashes follow the compile path
    if not hk: noself.append(a); continue                                     # the home defines no copy: nothing to collide with
    if AN.search(sym): anon.append(a); continue                               # (tools02e) an anonymous-namespace name is unique to its unit
    measured, cand = cand_of(a, sym)
    for x in sorted(cand):
        if x in rows:
            o = os.path.join(out, 'lv', x[:2], x[2:4], x, x + '.obj'); od = defs(o) if os.path.exists(o) else {}
        else:
            ncomp += 1; od = other_defs(x)
            if od is None: nocomp.append(x); continue                         # no catalog entry, or it does not compile here
            o = os.path.join(out, 'sd', x + '.obj')
        nchk += 1; k2 = od.get(sym)
        if not k2: continue
        line = '0x%s %s (%s) v 0x%s (%s): %s' % (a.upper(), 'selection 1 -> 2' if (a, sym) in selchg else 'new self', hk, x.upper(), k2, sym[:110])
        if hk == 'strong' or k2 == 'strong': stops.append(line + (' [tools02g: a landed object defines the symbol strongly]' if (a, sym) in selchg else ' [S2_CST-2: a landed object defines the new self]')); continue
        r = cmpself((sym, ho, o))
        open(os.path.join(out, 'COMDAT_CMP_self_%s_%s.txt' % (a, x)), 'w').write(r.stdout + r.stderr)
        if r.returncode == 0: same.append(line + ' [comdat_cmp IDENTICAL]'); continue
        if order is None:
            from shared_gates import catalog_order
            order = {y: i for i, y in enumerate(catalog_order())}
        if (a, sym) in selchg and x in true_homes(a, sym):   # (2026-12-31) x is the real home and a holds the copy: the three conditions of the caller-copy rule, with the roles so
            rf = refs(ho, sym); line = '0x%s home (%s) v 0x%s selection 1 -> 2 (%s): %s' % (x.upper(), k2, a.upper(), hk, sym[:110])
            if rf: stops.append(line + ' [comdat_cmp DIFFERENT and referenced in 0x%s (%s section %d): fix it now, an Option S thin row of the caller unit or a shared header body]' % (a.upper(), rf[0][0], rf[0][1]))
            elif a in t3emit.get(x, set()) and order.get(x, 1 << 30) < order.get(a, -1): sdebt.append(line + ' [comdat_cmp DIFFERENT, unreferenced; T3 pick-any debt, the home links first]')
            else: stops.append(line + ' [comdat_cmp DIFFERENT, no T3 pick-any debt line with the home first]')
            continue
        rf = refs(o, sym)   # EXTRA_RULES caller-copy rule (2026-12-15): only an unreferenced copy may stay as debt
        if (a, x, sym) in refok and x not in rows: pre.append((a, sym, x, o, line, rf)); continue
        if x in measured and not (x in t3emit.get(a, set()) and order.get(a, 1 << 30) < order.get(x, -1)):
            # (N4_TOOLS3, advisor ruling on patch 02) a DIFFERENT copy in an outside object that only the definer census found: stops when
            # code in its object references it; otherwise it is the kit's only if the kit changed it, which the HEAD compile below decides
            cr = refs(o, sym, code_only=True)
            if cr: stops.append(line + ' [comdat_cmp DIFFERENT and referenced from code in 0x%s (%s section %d): fix it now]' % (x.upper(), cr[0][0], cr[0][1]))
            else: pre.append((a, sym, x, o, line, rf))
            continue
        if rf: stops.append(line + ' [comdat_cmp DIFFERENT and referenced in 0x%s (%s section %d): fix it now, an Option S thin row of the caller unit or a shared header body]' % (x.upper(), rf[0][0], rf[0][1]))
        elif x in t3emit.get(a, set()) and order.get(a, 1 << 30) < order.get(x, -1): sdebt.append(line + ' [comdat_cmp DIFFERENT, unreferenced; T3 pick-any debt, the home links first]')
        else: stops.append(line + ' [comdat_cmp DIFFERENT, no T3 pick-any debt line with the home first]')
def alias_refs(path, want):
    """(N4_TOOLS3) a weak external (class 105) whose default is `want` (VC7.1 emits `??_E` so, defaulting to the `??_G` copy) and the
    sections that reference it: a vftable then reaches the copy by alias although nothing names `want` itself. [(alias, section)]"""
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0': off = struct.unpack_from('<I', r, 4)[0]; return d[strt + off:d.index(b'\0', strt + off)].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    names, weak, i = {}, [], 0
    while i < nsym:
        o = symp + i * 18; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); names[i] = nm(o)
        if cls == 105 and naux: weak.append((names[i], struct.unpack_from('<I', d, o + 18)[0]))
        i += 1 + naux
    return [(w, r_[0]) for w, t in weak if names.get(t) == want for r_ in refs(path, w)[:1]]
INCQ = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]*src/compiled/[^"]+)"', re.M)
def closure(src, read):
    """the src/compiled files a row's translation unit reads (its source and every `#include "...src/compiled/..."`, transitively), each
    text read with read(path) (the tree's, or HEAD's through git show); repo-relative paths"""
    seen, todo = set(), [src]
    while todo:
        p_ = todo.pop()
        if p_ in seen: continue
        seen.add(p_); t_ = read(p_)
        if t_ is None: continue
        for inc in INCQ.findall(re.sub(r'//[^\n]*', '', t_)):
            for base in (os.path.dirname(p_), 'rebuild/include'):
                q_ = os.path.normpath(os.path.join(base, inc))
                if q_.startswith('rebuild/src/compiled/'): todo.append(q_); break
    return seen
def head_objects(xs):
    """(N4_TOOLS3, advisor ruling) each outside row of xs compiled from HEAD's text, never by touching the gated tree: an object whose
    include closure (its src/compiled files; and rebuild/include when the kit stages a header) holds no kit FILES path is unchanged by
    construction (`same`); any other is compiled in OUT/head_tree, a copy of HEAD's rebuild/include plus HEAD's text of its src/compiled
    closure, with FABLE_HDR_OVERLAY pointing there first. Returns {row: 'same' | object path | None}."""
    kf = set()
    for l in open(os.path.join(kit, 'FILES.tsv'), encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if q and q[0]: kf.add(os.path.normpath(q[0]))
    hdr = any(p_.startswith('rebuild/include/') for p_ in kf)
    def tree(p_):
        try: return open(p_, encoding='utf-8', errors='replace').read()
        except OSError: return None
    def head(p_):
        r_ = subprocess.run(['git', 'show', 'HEAD:' + p_], capture_output=True)
        return r_.stdout.decode('utf-8', 'replace') if r_.returncode == 0 else None
    res, ht = {}, os.path.join(out, 'head_tree')
    for x in sorted(xs):
        src = os.path.normpath('rebuild/src/compiled/' + ent[x]['Source'])
        if not hdr and not ((closure(src, tree) | closure(src, head)) & kf) and os.environ.get('STRONGDEF_HEAD_COMPILE_ALL') != '1':
            res[x] = 'same'; continue                                        # STRONGDEF_HEAD_COMPILE_ALL=1 (tests): no shortcut
        if not os.path.isdir(os.path.join(ht, 'rebuild', 'include')):
            os.makedirs(ht, exist_ok=True)
            a_ = subprocess.run(['git', 'archive', 'HEAD', 'rebuild/include'], capture_output=True)
            subprocess.run(['tar', '-x', '-C', ht], input=a_.stdout, capture_output=True)
        for p_ in closure(src, head):
            t_ = head(p_)
            if t_ is None: continue
            os.makedirs(os.path.join(ht, os.path.dirname(p_)), exist_ok=True); open(os.path.join(ht, p_), 'w', encoding='utf-8').write(t_)
        o = os.path.join(out, 'sd_head', x + '.obj'); os.makedirs(os.path.dirname(o), exist_ok=True)
        fl = [f for f in ent[x].get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
        e_ = dict(os.environ); e_['FABLE_HDR_OVERLAY'] = os.path.abspath(os.path.join(ht, 'rebuild', 'include'))
        subprocess.run(['python3', '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', os.path.join(ht, src), o] + fl, capture_output=True, env=e_)
        res[x] = o if os.path.exists(o) else None
    return res
if pre:
    ho_ = head_objects({x for _, _, x, _, _, _ in pre})
    for a, sym, x, o, line, rf in pre:
        h = ho_.get(x)
        al = alias_refs(o, sym); how = ('referenced (%s), reviewed: DIFFCOPY_REF.tsv' % rf[0][0]) if rf and (a, x, sym) in refok else ('referenced from data (%s)' % rf[0][0]) if rf else ('reached by alias: %s (weak, default this copy) from %s' % (al[0][0][:40], al[0][1]) if al else 'unreferenced')
        if h == 'same':
            outside.append(line + ' [comdat_cmp DIFFERENT from the home; 0x%s\'s include closure holds no kit file, so the copy is HEAD\'s: pre-existing, listed; %s]' % (x.upper(), how)); continue
        if not h: stops.append(line + ' [TOOL ERROR: 0x%s did not compile from HEAD\'s text in %s; a landed row compiles at HEAD by definition, so this is the check failing, not the kit]' % (x.upper(), os.path.join(out, 'head_tree'))); continue
        r = subprocess.run(['python3', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'comdat_cmp.py'), '--norm-anon', sym, o, h], capture_output=True, text=True)
        open(os.path.join(out, 'COMDAT_CMP_head_%s_%s.txt' % (a, x)), 'w').write(r.stdout + r.stderr)
        if r.returncode == 0:
            outside.append(line + ' [comdat_cmp DIFFERENT from the home; IDENTICAL to 0x%s\'s own copy at HEAD: pre-existing, listed; %s]' % (x.upper(), how))
        else: stops.append(line + ' [comdat_cmp DIFFERENT, and 0x%s\'s copy is not IDENTICAL to its own copy at HEAD: the kit changes an outside copy]' % x.upper())
# (PLAN5 P4B_R13A) the gate's step 10 refuses a run file over 400 KB, and a large kit lists thousands of OUTSIDE / SAME copies: those
# listings go to numbered side files of at most _CAP bytes each, and STRONGDEF.txt keeps every other line (CLASH first) while it fits
_CAP = 350 * 1024
def _spill(name, tag, lines):
    """write `tag<TAB>line` lines to name.txt, name.2.txt, ... of at most _CAP bytes each; returns the file names"""
    files, buf, n, k = [], [], 0, 1
    for s in lines + [None]:
        x = None if s is None else tag + '\t' + s + '\n'
        if x is None or (buf and n + len(x.encode()) > _CAP):
            fn = name + ('' if k == 1 else '.%d' % k) + '.txt'; open(os.path.join(out, fn), 'w').write(''.join(buf)); files.append(fn)
            buf, n, k = [], 0, k + 1
        if x is not None: buf.append(x); n += len(x.encode())
    return files
of = _spill('OUTSIDE_COPIES', 'OUTSIDE', outside)
sf_ = _spill('SAME_COPIES', 'SAME', same) if same else []
with open(os.path.join(out, 'STRONGDEF.txt'), 'w') as f:
    for s in stops: f.write('CLASH\t' + s + '\n')
    body = ['OUTSIDE\t' + s + '\n' for s in outside] + ['SAME\t' + s + '\n' for s in same]
    if sum(len(x.encode()) for x in body) <= _CAP // 2: f.write(''.join(body))
    else:
        f.write('OUTSIDE\t%d pre-existing outside copies listed in %s\n' % (len(outside), ', '.join(of)))
        f.write('SAME\t%d identical pick-any copies listed in %s\n' % (len(same), ', '.join(sf_)))
    for s in sdebt: f.write('DEBT\t' + s + '\n')
    for s in noself: f.write('NOCOPY\t0x%s: the home object defines no copy of its new self\n' % s.upper())
    for s in anon: f.write('ANON\t0x%s: an anonymous-namespace self, unique to its unit (no other unit can define it)\n' % s.upper())
    for s in sorted(set(nocomp)): f.write('NOCOMPILE\t0x%s: no catalog entry, or it does not compile here (not read)\n' % s.upper())
    if sum(len(('HEAD\t' + s + '\n').encode()) for s in debt) <= _CAP // 2:
        for s in debt: f.write('HEAD\t' + s + '\n')
    else:   # (2026-12-19, CX1_CODAFREE_2: 6,060 HEAD-debt pairs on two shared stand-ins, 688 KB) HEAD debt spills like OUTSIDE / SAME
        hf = _spill('HEAD_DEBT', 'HEAD', debt); per = {}
        for s in debt: k = s.rsplit(': ', 1)[-1]; per[k] = per.get(k, 0) + 1
        for k in sorted(per): f.write('HEAD\t%d pre-existing strong-v-strong pairs on %s, listed in %s\n' % (per[k], k, ', '.join(hf)))
    for s in inlink: f.write('LINKED\t' + s + '\n')
    for s in nextfix: f.write('NEXTFIX\t' + s + '\n')
open(os.path.join(out, 'NEXTFIX_SYMBOLS.txt'), 'w').write(''.join(s + '\n' for s in sorted(nextsyms)))
print('strong-definition pre-check: %d row objects, %d self hits compiled, %d clashes, %d HEAD debt, %d with a declared definer (judged by the link), %d identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)' % (len(rows), checked, len(stops), len(debt), len(inlink), len(nextfix)))
print('selection-change check (tools02g): %d symbols an owner now emits pick-any instead of NODUPLICATES, read with the new selves' % len(selchg))
print('new-self check (S2_CST-2): %d new selves (%d homes define no copy, %d anonymous-namespace), %d candidate objects read (%d landed compiled, %d not compilable), %d define the self: %d identical pick-any copies, %d T3 pick-any debt, %d pre-existing outside copies listed (OUTSIDE_COPIES.txt)' % (len(newself), len(noself), len(anon), nchk, ncomp, len(set(nocomp)), len(same) + len(sdebt) + len(outside) + sum(' new self ' in s for s in stops), len(same), len(sdebt), len(outside)))
if stops: print(*stops[:20], sep='\n'); sys.exit(1)
