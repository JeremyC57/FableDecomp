#!/usr/bin/env python3
"""select32.py (Codex pass 32, 2026-12-10): every function of Fable.exe that is not reproduced by genuine, byte-matching C++ today.

Owner, 2026-12-10: "create a new hand off with the remaining non matching rows for codex ... release any lingering claims on the
unmatched rows so we actually give the full amount to codex".

Four sources, nothing else is left (full scan 2026-12-09, docs/journal/2026-12/2026-12-09_full_scan.md, re-derived here):
  UNMATCHED  rebuild/manifest/functions.tsv minus the landed catalog minus the 35 interior rows = UNMATCHED_ROWS.tsv (199 rows; checked)
  FIX        landed rows that no longer byte-match and that the FIX / FAB agents could not close (pending/2026-12-10_fix_nonmatching:
             0x00BDC510, 0x00BF4570), at their true extents (catalog lengths 1131 / 4431 are short)
  T1B        Tier-1b functions (pending/2026-12-06_alloc_factories/POOL_T1B.tsv) that are real retail functions but have no manifest row
             and did not land (held by T1B10..T1B14; pending/2026-12-08_t1b*_held)
  BAKED      landed rows graded `baked_address` (tools/landed_metrics.py: they type in a retail vftable / data / IAT address)
Writes ../rows.tsv (the 9-column selection build.py reads) and ../ISSUES.tsv. Reads the repo only; no retail bytes.
"""
import csv, os, re, sys, bisect, collections
csv.field_size_limit(10**9)
R = '/home/user/FableDecomp'
HERE = os.path.dirname(os.path.abspath(__file__)); PKG = os.path.dirname(HERE)
M = f'{R}/rebuild/candidates/manual'
PD = f'{M}/pending'

man = {r['address'].lower().replace('0x', ''): r for r in csv.DictReader(open(f'{R}/rebuild/manifest/functions.tsv', encoding='utf-8-sig'), delimiter='\t')}
cat = {r['address'].lower(): (r['name'], int(r['length'] or 0)) for r in csv.DictReader(open(f'{R}/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8-sig'), delimiter='\t')}
ks = sorted(cat)
def inside(a):
    i = bisect.bisect_right(ks, a) - 1
    return i >= 0 and int(ks[i], 16) <= int(a, 16) < int(ks[i], 16) + max(cat[ks[i]][1], 1)
unm = [r for r in csv.DictReader(open(f'{M}/UNMATCHED_ROWS.tsv'), delimiter='\t')]
derived = sorted(a for a in man if a not in cat and not inside(a))
assert derived == sorted(r['address'].lower() for r in unm), 'UNMATCHED_ROWS.tsv is not manifest - catalog - interior: rebuild it first'

# T3 port lines and open claims that name a row (land_check.py's own hold rules)
t3 = collections.defaultdict(list)
for l in open(f'{M}/naming/T3_PORT_QUEUE.tsv').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) > 2:
        for x in {f[1].lower().replace('0x', '')} | {x.lower() for x in re.findall(r'0x([0-9a-fA-F]{8})', f[1] + ' ' + f[2])}: t3[x].append(f[0])

# Ego_d names: the debug PDB's carved function list, by demangled qualified name
EGOD = collections.defaultdict(list)
for l in open(f'{R}/ghidra_out/egod_carved_functions.tsv'):
    if l.startswith('#'): continue
    o_, off, ln_, k_, n_ = l.rstrip('\n').split('\t', 4)
    EGOD[n_].append(o_)
def demangle_leaf(leaf):
    m = re.match(r'\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@', leaf or '')
    if not m: return None
    return '::'.join(list(reversed([s for s in m.group(2).split('@') if s])) + [m.group(1)])
def leaf_of(path):
    try:
        for x in open(path, encoding='utf-8', errors='replace'):
            if x.startswith('// Leaf:'):
                s = x.split(); return s[2] if len(s) > 2 else None
    except OSError: pass
    return None
def egod_name(mod, nm, draft):
    qs = []
    if nm.startswith('?'): qs.append(demangle_leaf(nm))
    elif '::' in nm: qs.append(nm)
    elif mod not in ('_global', '_gapscan', '?', ''): qs.append(f'{mod}::{nm}')
    if draft and draft != '-': qs.append(demangle_leaf(leaf_of(f'{R}/{draft}')))
    for q in qs:
        if q and EGOD.get(q) and not re.search(r'(vfunc|sub_|FUN_|Unproven)', q): return q, EGOD[q][0]
    return '-', '-'

GRADE = re.compile(r'(DIFFER\(\d+v\d+\)|RELOCATION_MATCH|MATCH|SRC_FAIL|TCC_FAIL|COMPILE_FAIL)')
rows, issues = [], []
def add(cls, a, ln, mod, nm, grade, draft, holder, summary, extras='', iss=()):
    a = a.lower()
    en, ob = egod_name(mod, nm, draft)
    iss = list(iss)
    if a in t3: iss.append('T3_PORT(' + ','.join(sorted(set(t3[a]))) + ')')
    if a.startswith('012'): iss.append('FUNCLET')
    if draft == '-': iss.append('NEVER_DRAFTED')
    if re.search(r'\$S/w22/', summary): iss.append('NOTES_IN_B_SCRATCH')
    rows.append([a, str(ln), grade, draft, en, ob, re.sub(r'[\t\n]', ' ', summary), extras, f'{mod}|{nm}'])
    issues.append([a, f'{mod}::{nm}' if mod not in ('_global', '') else nm, cls, holder, str(ln), grade, ';'.join([cls] + iss), draft])

# 1. UNMATCHED_ROWS.tsv
for r in unm:
    a = r['address'].lower(); st = re.sub(r'^reserved \(Codex pass 32, 2026-12-10; owner released every claim for it; was: (.*)\)$', r'\1', r['status'])   # the status before this pass
    kind = st.split(' (')[0]
    g = GRADE.search(r['best_grade_on_record'] or '')
    grade = g.group(1) if g else 'UNGRADED'
    draft = r['closest_version'] or '-'
    if draft != '-' and not os.path.isfile(f'{R}/{draft}'): draft = '-'
    iss = []
    if r['catalogue'] != 'original': iss.append('EXTENT_ESTIMATE')
    if st.startswith('held (owner') or 'object-grouping' in st: iss.append('HELD_OBJECT_MODE')
    elif kind in ('held', 'escalated', 'blocked', 'terminal'): iss.append(kind.upper())
    elif kind == 'parked' and 'never drafted' not in st: iss.append('PARKED_NEAR')
    if 'Codex' in (r['best_grade_on_record'] or '') or 'codex' in (r['best_grade_on_record'] or ''): iss.append('EARLIER_CODEX')
    holder = 'acctB (stopped)' if 'acctB' in st else ('owner hold' if 'owner' in st.split(';')[0] else '-')
    m = man[a]
    add('UNMATCHED', a, r['length_estimate'], m['module'], m['name'], grade, draft, holder,
        f"{st} | best on record: {r['best_grade_on_record'] or '-'} | grades on record: {r['grades_on_record']} | catalogue: {r['catalogue']}",
        iss=iss)

ent = {}
t = open(f'{R}/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for blk in re.split(r'\[pscustomobject\]@\{', t)[1:]:
    kv = dict(re.findall(r"(\w+)\s*=\s*'([^']*)'", blk))
    if 'Address' in kv and 'Source' in kv: ent[kv['Address'].lower()] = kv
def landed(a):   # extras: the landed source and test of a row this pass replaces
    e = ent[a]; x = [f"R:rebuild/src/compiled/{e['Source']}=landed/{os.path.basename(e['Source'])}"]
    if e.get('TestSource'): x.append(f"R:rebuild/tests/{e['TestSource']}=landed/{os.path.basename(e['TestSource'])}")
    return ';'.join(x)

# 2. FIX leftovers (landed rows whose source does not byte-match; true extents)
FX = f'{PD}/2026-12-10_fix_nonmatching/escalations'
add('FIX', '00bdc510', 1134, 'CEngineLandscapeMap', 'UpdateForeground', 'DIFFER(1134v1134)',
    f'rebuild/candidates/manual/pending/2026-12-10_fix_nonmatching/escalations/00bdc510_FAB2/00bdc510_nearmatch.cpp', 'A FIX5/6/7 + FAB2 (released)',
    'landed row that no longer byte-matches (full scan 2026-12-09). Near match: one operand order, the new[] count imul at 0x00BDC6F7 '
    '(c2 kind-15 temp numbering, symbol 70 v the 71 retail needs). True extent 1134 B (catalog says 1131: REBOUNDS line in FAB2 ESCALATE.md). '
    'Every attempt and the measurement scripts: escalations/00bdc510_FIX5, _FIX6, _FIX7, _FAB2 (ESCALATE.md each). The plan the coordinator '
    'had queued next (FableWin /Od statement order + an automated IL-probe spelling search): pending/2026-12-10_fix_nonmatching/BRIEF_FIX10.md.',
    extras=landed('00bdc510'), iss=['LANDED_REPLACE', 'ESCALATED'])
add('FIX', '00bf4570', 4880, 'CEngineLandscapePatch', 'RenderForeground', 'DIFFER(4896v4880)',
    'rebuild/candidates/manual/pending/2026-12-10_fix_nonmatching/escalations/00bf4570_FIX9/rows/00bf4570.cpp', 'A FIX8/FIX9 (released)',
    'landed row that no longer byte-matches (the landed source is a 316-byte stub of a 4880-byte function). FIX9: 15 masked hunks, one real '
    'site left: the StartCaptureBlock capture at 0x00BF45A0 (two read-modify-writes not fused into memory operands; old VS flag through al->bl), '
    '11 B + 5 B of alignment it shifts. Ego_r 0x00A39260 has the fused form too, so it is source form. Lead: landed 0x00B54890 RenderRain '
    'compiles to retail\'s fused sequence; fusion depends on the rest of the body. Two fitted changes need rulings (RN-FIX9-1 / RN-FIX9-2). '
    'Headers (3 add-only opt-ins), 12 table adds and REBOUNDS 4431->4880 are in escalations/00bf4570_FIX9/. True extent 4880.',
    extras='R:rebuild/candidates/manual/pending/2026-12-10_fix_nonmatching/escalations/00bf4570_FIX9/HEADERS=hdr_overlay_fix9;' + landed('00bf4570'),
    iss=['LANDED_REPLACE', 'ESCALATED', 'EXTENT'])

# 3. Tier-1b functions with no manifest row
T1B_DRAFT = {
    '0062cbb0': '2026-12-08_t1b14_held/drafts/62cbb0/b.cpp', '0062d190': '2026-12-08_t1b14_held/drafts/62d190/b.cpp',
    '00985a60': '2026-12-08_t1b14_held/drafts/985a60/b.cpp', '00986830': '2026-12-08_t1b14_held/drafts/986830/b.cpp',
    '00d0fe80': '2026-12-08_t1b10_held/d0fe80/base.cpp', '00d109f0': '2026-12-08_t1b11_held/drafts/00d109f0_held.cpp',
    '00d27d20': '2026-12-08_t1b13_held/drafts/d27d20/held.cpp', '00d767f0': '2026-12-08_t1b14_held/drafts/d767f0/v7.cpp',
    '00e200b0': '2026-12-08_t1b14_held/drafts/e200b0/v6.cpp', '00e8d2d0': '2026-12-08_t1b14_held/drafts/e8d2d0/base.cpp',
    '00eea240': '2026-12-08_t1b14_held/eea240/v4.cpp'}
held = {}
for d in sorted(os.listdir(PD)):
    if re.match(r'2026-12-08_t1b\d+.*held', d) and os.path.exists(f'{PD}/{d}/HELD.tsv'):
        for l in open(f'{PD}/{d}/HELD.tsv').read().splitlines()[1:]:
            f = l.split('\t')
            if len(f) > 3: held[f[0].lower()] = f'{d}: {f[2]}: {f[3]}'   # newest held folder wins (sorted)
for l in open(f'{PD}/2026-12-06_alloc_factories/POOL_T1B.tsv').read().splitlines():
    f = l.split('\t')
    if not f or not re.fullmatch(r'[0-9a-fA-F]{8}', f[0]): continue
    a = f[0].lower()
    if a in cat or a in man: continue
    dm = demangle_leaf(f[2]) or f[2]
    mod, nm = dm.rsplit('::', 1)
    short = a.lstrip('0')
    extras = ';'.join(f'N:{d}/{sub}/{short}=t1b_drafts/{d}' for d in sorted(os.listdir(PD)) if re.match(r'2026-12-08_t1b', d)
                      for sub in ('drafts', '.') if os.path.isdir(f'{PD}/{d}/{sub}/{short}'))
    add('T1B', a, f[1], mod, f[2], 'HELD_NEAR', f'rebuild/candidates/manual/pending/{T1B_DRAFT[a]}', 'A tier 1b (released)',
        'real retail function with no manifest row (Tier-1b pool, pending/2026-12-06_alloc_factories/POOL_T1B.tsv; mangled name from the PDB). '
        + held.get(a, 'held: see the t1b*_held folders')
        + ' | best_draft.cpp is one of several drafts (the T1B agents left one per form they measured); t1b_drafts/ holds them all, and the '
        'HELD / NOTES lines in prior/ say which form gave which grade. Some drafts #include .inc pieces from the same folder.', extras=extras,
        iss=['UNLISTED', 'HELD_OBJECT_MODE' if 'compile_order' in held.get(a, '') else 'HELD_NEAR'])

# 4. landed rows graded baked_address (tools/landed_metrics.py; full scan 2026-12-09)
for a in ('0099a410', '00c16580', '00c22a00', '00cd3f40'):
    m = man[a]
    add('BAKED', a, cat[a][1], m['module'], m['name'], 'MATCH(baked_address)', f"rebuild/src/compiled/{ent[a]['Source']}", 'landed',
        f"landed and byte-matching, but its source types in a retail vftable / data / IAT address (grade baked_address, counted apart "
        f"from genuine coverage). Replace the typed-in address with the real symbol (a declared global, vftable or import) and keep the match. "
        f"Landed source: rebuild/src/compiled/{ent[a]['Source']} (shipped as best_draft.cpp and in landed/ with its test).", extras=landed(a), iss=['LANDED_REPLACE', 'BAKED_ADDRESS'])

with open(f'{PKG}/rows.tsv', 'w') as o:
    for r in rows: o.write('\t'.join(r) + '\n')
with open(f'{PKG}/ISSUES.tsv', 'w') as o:
    o.write('address\tname\tset\tprevious_holder\tlength\tgrade_on_record\tissues\tdraft\n')
    for r in issues: o.write('\t'.join(r) + '\n')
c = collections.Counter(r[2] for r in issues)
print('rows', len(rows), dict(c), 'bytes', sum(int(r[1]) for r in rows))
print('issues', collections.Counter(x.split('(')[0] for r in issues for x in r[6].split(';')[1:]).most_common())
print('egod names', sum(r[4] != '-' for r in rows))
