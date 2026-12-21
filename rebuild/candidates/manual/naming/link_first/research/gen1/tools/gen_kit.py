#!/usr/bin/env python3
"""gen_kit.py KIT ROWS.txt : GEN1 step 6, a generated link-only stand-in kit (owner 2026-12-21 "Allow generated names"; EXTRA_RULES
"generated link-only stand-in names for addresses with no name evidence"). Run under gen1/env.sh with FABLE_ROOT = a clean worktree at the
kit's base (eda20beeb4 or later: naming_status knows generated_linkonly).

Inputs: $GEN/CANDIDATES.tsv (tier B list after every exclusion), $GEN/FAMILY_STEMS.tsv (main-reviewed stems), ROWS.txt (addresses).
Per row (rename target from the shape: free / C function name; member name with the class token kept; ctor / dtor / op class name):
  1. the new identifier is <stem>_<addr> (<Class>_<stem>_<addr> where the row's RTTI vftable owner is one class with no shared header);
  2. identifier tokens of code only are renamed in the row source and its test (never comments or strings); the `// Leaf:` line takes the
     new self, and a `// Name:` note says the name is generated link-only for insufficient naming evidence;
  3. pre-proof before respell_batch: HEAD text and new text compiled at the row's own path (catalog flags, cc.py); the symbol diff must be
     exactly old self -> new self (a ctor / dtor / op class rename may also move only that class's own ??_7 / ??_R symbols), and
     objeq_rename must PASS on the whole object. Anything else -> LEFT (the row is never edited).
Then: respell_batch prep (clean tree) -> edits -> respell_batch build --kit-id KIT; the kit gets DESCRIPTIVE.tsv (basis generated:link-only),
EXPECTED_MOVES predicted (old status -> generated_linkonly) and checked with the tracker on the worktree with the kit's descriptive and self
lines applied (a mismatch stops), and README.md. Kit: $FABLE_KITS_OUT/KIT; the respell_batch _work goes to $GEN/kitwork/KIT/_work."""
import os, sys, csv, re, json, shutil, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_lib as G
from shapes import demangle_parts, shape_key
S = os.environ['S']; GEN = os.environ.get('GEN', S + '/gen1'); W = os.environ['FABLE_ROOT']
KIT, ROWSF = sys.argv[1], sys.argv[2]
OUT = os.path.join(os.environ.get('FABLE_KITS_OUT', S + '/codex_review/kits'), KIT); WORK = os.path.join(GEN, 'kitwork', KIT)
BASIS = 'generated:link-only'
os.chdir(W)
sys.path.insert(0, os.path.join(G.LT, 'naming_batch')); import census_pairs as CP
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def die(m): print('GEN_KIT_STOP', m); sys.exit(1)
if sh(['git', 'status', '--porcelain', '--', 'rebuild']).stdout.strip(): die('worktree not clean under rebuild/')
if sh(['git', 'merge-base', '--is-ancestor', 'eda20beeb4', 'HEAD']).returncode: die('base older than eda20beeb4 (no generated_linkonly in the tracker)')
BASE = sh(['git', 'rev-parse', '--short=10', 'HEAD']).stdout.strip()
ent = CP.catalog(W)
cand = {r['address']: r for r in csv.DictReader(open(GEN + '/CANDIDATES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
stems = {}
for l in open(GEN + '/FAMILY_STEMS.tsv').read().splitlines():
    if l.startswith('#') or l.startswith('family\t'): continue
    f = l.split('\t')
    if f[7] == 'R9': stems[f[0]] = dict(rename=f[2], stem=f[4], basis=f[9])
rows = [x.strip().lower() for x in open(ROWSF).read().split() if re.fullmatch(r'[0-9a-fA-F]{8}', x.strip())]
# in-flight first (common brief: before you stage, write every address you will edit)
inf = S + '/p7_inflight/GEN1.txt'; have = set(open(inf).read().split()) if os.path.exists(inf) else set()
with open(inf, 'a') as f:
    for a in rows:
        if a not in have: f.write(a + '\n')
pause = set()
for pf in os.environ.get('FABLE_PAUSE_FILES', '').split():
    if os.path.exists(pf): pause |= set(re.findall(r'\b([0-9a-f]{8})\b', open(pf).read().lower()))
os.makedirs(WORK, exist_ok=True); PW = os.path.join(WORK, 'pre'); os.makedirs(PW, exist_ok=True)
left, plan = [], {}
_rf = os.path.join(WORK, 'REFUSED.tsv')
if os.path.exists(_rf) and os.path.basename(ROWSF) == 'rows_next.txt':
    left += [tuple(l.split('\t')[:3]) for l in open(_rf).read().splitlines() if l.strip()]
elif os.path.exists(_rf): os.remove(_rf)
def note_text(r, stem, k, cls, new_ident):
    s = ('// Name: %s is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was\n'
         '//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes\n'
         '//   <stem>_<address>; the stem (%s) says what the body does. descriptive_names.tsv basis %s; later evidence replaces it.\n' % (new_ident, stem, BASIS))
    if k in ('member', 'vmember', 'smember'):
        s += '//   The class token %s is a pre-existing stand-in, kept because renaming it would move other symbols.\n' % cls
    return s
for a in rows:
    r = cand.get(a)
    if not r: left.append((a, '-', 'not in CANDIDATES.tsv')); continue
    if a in pause: left.append((a, r['self'], 'address in a pause file')); continue
    st = stems.get(r['self'])
    if not st or st['stem'].startswith(('(', 'NEEDS', 'RedBlackTree')): left.append((a, r['self'], 'no generator stem for the family')); continue
    k, ident, cls = demangle_parts(r['self'])
    rcl = sorted(set(x.split('@')[0] for x in r['vft_slots'].split(';') if x))
    stem = (rcl[0].replace('::', '_') + '_' + st['stem']) if len(rcl) == 1 and k not in ('ctor', 'dtor', 'op') else st['stem']
    if k in ('ctor', 'dtor', 'op'): old, new = cls, '%s_%s' % (st['stem'], a)
    else: old, new = ident, '%s_%s' % (stem, a)
    kv = ent[a]; src = os.path.join(W, 'rebuild/src/compiled', kv['Source']); head = open(src, newline='').read()
    tst = os.path.join(W, 'rebuild/tests', kv['TestSource']) if kv.get('TestSource', '-') not in ('', '-') else ''
    member = k in ('member', 'vmember', 'smember')
    ren = (lambda txt: G.rename_member(txt, cls, old, new)) if member else (lambda txt: G.rename_tokens(txt, {old: new}))
    newtxt, n = ren(head)
    if n == 0: left.append((a, r['self'], 'identifier %s not found in code tokens' % old)); continue
    ho = os.path.join(PW, a + '.head.obj'); no = os.path.join(PW, a + '.new.obj')
    ok, log = G.cc(src, ho, kv)
    if not ok: left.append((a, r['self'], 'HEAD text does not compile: ' + log[-120:].replace('\n', ' '))); continue
    try:
        open(src, 'w', newline='').write(newtxt); ok, log = G.cc(src, no, kv)
    finally: open(src, 'w', newline='').write(head)
    if not ok: left.append((a, r['self'], 'renamed text does not compile: ' + log[-160:].replace('\n', ' '))); continue
    hn, nn = G.name_set(ho), G.name_set(no); rh, rn = sorted(hn - nn), set(nn - hn); pairs, unp = [], []
    for x in rh:
        y = G.mangled_sub(x, old, new)
        if y in rn: pairs.append((x, y)); rn.discard(y)
        else: unp.append(x)
    selfp = [y for x, y in pairs if x == r['self']]
    derived = lambda x: k in ('ctor', 'dtor', 'op') and x.startswith(('??_7', '??_R')) and (cls + '@@') in x
    extra = [x for x, y in pairs if x != r['self'] and not derived(x)]
    if not selfp: left.append((a, r['self'], 'the HEAD self is not the symbol that moved (pairs %s; unpaired %s / %s)' % (pairs[:2], unp[:2], sorted(rn)[:2]))); continue
    if extra or unp or rn: left.append((a, r['self'], 'other symbols move with the rename: %s' % ', '.join((extra + unp + sorted(rn))[:3]))); continue
    okq, lines = G.objeq(ho, no, pairs, os.path.join(PW, a + '.map'))
    if not okq: left.append((a, r['self'], 'objeq_rename FAIL: ' + ' | '.join(lines[-3:]))); continue
    newself = selfp[0]
    final = G.set_leaf(newtxt, newself)
    nt = note_text(r, stem, k, cls, new)
    m = re.search(r'^// Leaf:[^\n]*\n', final, re.M)
    final = final[:m.end()] + nt + final[m.end():] if m else nt + final
    tnew = None
    if tst and os.path.exists(tst):
        tt = open(tst, newline='').read()
        t2, tn = (G.rename_member_uses(tt, cls, old, new) if member else ren(tt))
        if tn:
            # the respelt test must still compile (standalone program); otherwise the test keeps its HEAD text (it links nothing of the row)
            to = os.path.join(PW, a + '.test.obj')
            try:
                open(tst, 'w', newline='').write(t2); tok, tlog = G.cc(tst, to, {})
            finally: open(tst, 'w', newline='').write(tt)
            if tok: tnew = t2
            else: print('NOTE %s: the respelt test does not compile; the test keeps its HEAD text' % a)
    plan[a] = dict(src=src, final=final, tst=tst, tnew=tnew, old=r['self'], new=newself, stem=stem, ident_old=old, ident_new=new, shape=shape_key(r['self']),
                   kind=k, cls=cls, family=r['self'], basis=st['basis'], refs=r['refs'], rcl=rcl)
print('pre-proof: %d rows planned, %d left' % (len(plan), len(left)))
if os.environ.get('GEN_PRE_ONLY'):
    for a, p in sorted(plan.items()): print('PLAN', a, p['shape'], p['old'], '->', p['new'])
    for x in left: print('LEFT', *x)
    sys.exit(0)
if not plan: die('nothing to build')
# respell_batch prep on the clean tree
os.makedirs(OUT, exist_ok=True)
kt = os.path.join(WORK, KIT + '.tsv')
with open(kt, 'w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for a, p in sorted(plan.items()): f.write('\t'.join([a, 'GEN', 'self', 'self', 'respell_existing_model', p['new'], a, '']) + '\n')
RB = os.path.join(G.LT, 'naming_batch/respell_batch.py')
if os.path.islink(os.path.join(OUT, '_work')) or os.path.exists(os.path.join(OUT, '_work')): shutil.rmtree(os.path.join(OUT, '_work'), ignore_errors=True)
r = sh(['python3', RB, 'prep', kt, OUT]); print(r.stdout[-600:], r.stderr[-600:])
if r.returncode: die('respell_batch prep failed')
# the edits
for a, p in plan.items():
    open(p['src'], 'w', newline='').write(p['final'])
    if p['tnew'] is not None: open(p['tst'], 'w', newline='').write(p['tnew'])
r = sh(['python3', RB, 'build', kt, OUT, '--kit-id', KIT]); open(os.path.join(WORK, 'build.log'), 'w').write(r.stdout + r.stderr); print(r.stdout[-1500:], r.stderr[-800:])
if r.returncode: die('respell_batch build failed (%s/build.log)' % WORK)
ok_rows = set(open(os.path.join(OUT, 'rows.txt')).read().split())
rb_left = [l.split('\t') for l in open(os.path.join(OUT, 'LEFT.tsv')).read().splitlines()[1:] if l.strip()]
# a respell_batch LEFT line that keeps a table line because a landed source outside the kit still spells the old self and has no census
# proof (a stale or missing census entry) would stop land_check step 3b: the row leaves the kit and the kit is rebuilt without it
resid = sorted({l[0] for l in rb_left if 'no census proof' in l[-1]})
if resid:
    rf = os.path.join(WORK, 'REFUSED.tsv')
    with open(rf, 'a') as f:
        for l in rb_left:
            if l[0] in resid: f.write('\t'.join([l[0], l[2], 'land_check 3b would stop: ' + l[-1]]) + '\n')
    sh(['git', 'checkout', '-q', '--', 'rebuild'])
    nr = os.path.join(WORK, 'rows_next.txt'); open(nr, 'w').write(''.join(a + '\n' for a in rows if a not in resid))
    print('GEN_KIT_RETRY without', ' '.join(resid)); sys.stdout.flush()
    os.execv(sys.executable, [sys.executable, os.path.abspath(__file__), KIT, nr])
selfsyms = {l.split('\t')[0]: l.split('\t')[1] for l in open(os.path.join(OUT, 'SELF_SYMBOLS.tsv')).read().splitlines() if l.strip() and not l.startswith('address')}
for a in ok_rows:
    if selfsyms.get(a) != plan[a]['new']: die('SELF_SYMBOLS %s reads %s, planned %s' % (a, selfsyms.get(a), plan[a]['new']))
# DESCRIPTIVE.tsv
def dnote(p):
    what = {'function': 'function name', 'member': 'member name (class token %s kept: renaming it would move other symbols)' % p['cls'],
            'class': 'class name (1:1 rename of the HEAD struct)'}[('class' if p['kind'] in ('ctor', 'dtor', 'op') else 'member' if p['cls'] else 'function')]
    ev = ('class from the RTTI vftable owner %s; ' % p['rcl'][0]) if len(p['rcl']) == 1 and p['kind'] not in ('ctor', 'dtor', 'op') else 'no class evidence (class-less stem); '
    return ('generated link-only stand-in, insufficient naming evidence (no PDB set, symbol map, RTTI, string or SDK name; RP1 R9). Stem %s: %s. '
            '%swas the shared stand-in %s; generated %s; exe reference: %s' % (p['stem'], p['basis'], ev, p['old'], what, p['refs'] or 'none'))
with open(os.path.join(OUT, 'DESCRIPTIVE.tsv'), 'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(ok_rows): f.write('\t'.join(['add', a, plan[a]['new'], BASIS, dnote(plan[a]).replace('\t', ' ')]) + '\n')
# expected moves: predicted, then checked with the tracker on the worktree with the kit's descriptive and self lines applied
base = json.load(open(os.path.join(OUT, '_work', 'base.json')))
pred = {}
for a in sorted(ok_rows):
    b = base.get(a, {}); others = [x for x in (b.get('names') or []) if x != plan[a]['old']]
    if not others and b.get('status') != 'generated_linkonly': pred[a] = (b.get('status', '-'), 'generated_linkonly')
rbm = [l.split('\t') for l in open(os.path.join(OUT, 'EXPECTED_MOVES.tsv')).read().splitlines()[1:] if l.strip()]
if rbm: die('respell_batch predicted moves for a generated kit: %s' % rbm[:3])
keep = {p_: open(p_, 'rb').read() for p_ in ('rebuild/oracles/descriptive_names.tsv', 'rebuild/oracles/self_symbols.tsv')}
try:
    with open('rebuild/oracles/descriptive_names.tsv', 'a', encoding='utf-8') as f:
        for a in sorted(ok_rows): f.write('%s\t%s\t%s\t%s\n' % (a, plan[a]['new'], BASIS, 'kit check'))
    sl = open('rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().rstrip('\n').split('\n')
    sl = ['\t'.join([q.split('\t')[0], plan[q.split('\t')[0]]['new']] + q.split('\t')[2:3] + [plan[q.split('\t')[0]]['new']]) if q.split('\t')[0] in ok_rows else q for q in sl]
    open('rebuild/oracles/self_symbols.tsv', 'w', encoding='utf-8').write('\n'.join(sl) + '\n')
    sh(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', WORK + '/trk_after', '--dump-rec', WORK + '/after.json'], check=True)
finally:
    for p_, b_ in keep.items(): open(p_, 'wb').write(b_)
aft = json.load(open(WORK + '/after.json')); stv = lambda d, x: (d.get(x) or {}).get('status', '-')
mv = {x: (stv(base, x), stv(aft, x)) for x in set(base) | set(aft) if stv(base, x) != stv(aft, x)}
bad = [(x, mv.get(x), pred.get(x)) for x in sorted(set(mv) | set(pred)) if mv.get(x) != pred.get(x)]
with open(os.path.join(OUT, 'EXPECTED_MOVES.tsv'), 'w') as f:
    f.write('address\tfrom\tto\n'); f.write(''.join('%s\t%s\t%s\n' % (x, fr, to) for x, (fr, to) in sorted(pred.items())))
if bad: die('tracker check differs from the prediction: %s' % bad[:5])
# README
fam = collections.Counter(plan[a]['family'] for a in ok_rows); shp = collections.Counter(plan[a]['shape'] for a in ok_rows)
L_all = left + [(l[0], l[2], 'respell_batch: ' + l[-1]) for l in rb_left]
lines = ['# %s: %d generated link-only stand-in names (`<stem>_<addr>`) for addresses with no name evidence; each was one of many rows sharing a stand-in spelling' % (KIT, len(ok_rows)), '',
         'GEN1 pilot of the generated-names tool (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence"). '
         'Built with `gen_kit.py` (GEN1 scratch tool) over `respell_batch.py prep / build` at %s. **REVIEW** (first generated kit).' % BASE, '',
         '**Problem.** Each self was a stand-in spelling shared by many rows at different addresses (link-first group 1 collision: LNK2005, or callers bound to another body). '
         'RP1 found no name evidence for any of these addresses (recipe R9: no PDB set, symbol map, RTTI, string or SDK name), and none has a landed binder of its spelling.', '',
         '**Edit.** Identifier tokens of code only (never comments or strings): the free / C function name, or the member name (the class token, a pre-existing stand-in, is kept: '
         'renaming it would move other symbols), becomes `<stem>_<addr>`. Stems come from the main-reviewed FAMILY_STEMS.tsv (behavioural, class-less unless the row\'s RTTI vftable owner is one class). '
         'Each row source gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence, generated link-only); tests that spell the old identifier are respelt the same way.', '',
         '**Proof.** Per row, before the kit: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object '
         '(GEN1 step 3 probe: byte-identical for every symbol shape). respell_batch then proves each row again (objeq_rename, RENAME.tsv).', '',
         '**Rows (%d).** Shapes: %s.' % (len(ok_rows), ', '.join('%s %d' % kv for kv in sorted(shp.items()))), '']
for a in sorted(ok_rows):
    p = plan[a]; lines.append('- 0x%s `%s` -> `%s` (%s; family `%s`)' % (a.upper(), p['old'], p['new'], p['shape'], p['stem']))
lines += ['', '**Families.** ' + '; '.join('`%s` x%d' % kv for kv in fam.most_common()) + '. Each family keeps its other definers; this kit reads "definers reduced", not "cleared".', '',
          '**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only` (the tracker counts these as `generated_linkonly`, apart from proven and hand descriptive names, eda20beeb4). '
          'No spelling is in a PDB name set or the symbol map; tier A / C names always win and replace these when evidence turns up.', '',
          '**Moves.** EXPECTED_MOVES.tsv: %d rows -> generated_linkonly (predicted, and checked with the tracker on the worktree with the kit\'s lines applied).' % len(pred), '',
          '**Left.** %d (LEFT.tsv%s).' % (len(L_all), '; GEN_LEFT.tsv has the generator\'s own refusals' if left else ''), '',
          '## Landing',
          '- Queue subject: `land: %d generated link-only stand-in names (<stem>_<addr>) for addresses with no name evidence, each one of a shared stand-in spelling (%s), %d rows, %d tracker moves to generated_linkonly (GEN kit %s)`' % (len(ok_rows), ', '.join(sorted({plan[a]['stem'] for a in ok_rows}))[:200], len(ok_rows), len(pred), KIT),
          '- Body: `Owner 2026-12-21 "Allow generated names": rows with no name evidence (RP1 R9) that shared one stand-in spelling each take <stem>_<addr>, the stem from the reviewed FAMILY_STEMS.tsv. Identifier-only edits (function or member name), objeq_rename PASS per row on the whole object; descriptive_names basis generated:link-only; the tracker counts them as generated_linkonly. Built at %s.`' % BASE, '']
open(os.path.join(OUT, 'README.md'), 'w').write('\n'.join(lines))
with open(os.path.join(OUT, 'GEN_LEFT.tsv'), 'w') as f:
    f.write('address\tself\treason\n'); f.write(''.join('\t'.join(x) + '\n' for x in left))
# _work out of the kit
if os.path.exists(os.path.join(WORK, '_work')): shutil.rmtree(os.path.join(WORK, '_work'))
shutil.move(os.path.join(OUT, '_work'), os.path.join(WORK, '_work'))
# in-flight: keep only the rows the kit carries
keepset = set(ok_rows); cur = open(inf).read().split()
open(inf, 'w').write(''.join(x + '\n' for x in cur if x in keepset or x not in set(rows) | {l[0] for l in left}))
print('GEN_KIT_DONE %s rows %d left %d (generator %d, respell_batch %d) moves %d base %s' % (KIT, len(ok_rows), len(L_all), len(left), len(rb_left), len(pred), BASE))
