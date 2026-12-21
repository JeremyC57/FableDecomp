#!/usr/bin/env python3
"""gen_kit2.py KIT ROWS.txt : GEN2 (from GEN1's gen_kit.py; amendment 2026-12-21 and rulings 35870614a5: stems keyed on body hash,
template-member classes). GEN1 step 6 text follows, a generated link-only stand-in kit (owner 2026-12-21 "Allow generated names"; EXTRA_RULES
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
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, os.path.join(os.environ['S'], 'gen1', 'tools'))
import gen_lib as G
from shapes import demangle_parts, shape_key
S = os.environ['S']; GEN = os.environ.get('GEN', S + '/gen2'); W = os.environ['FABLE_ROOT']
STEMS = os.environ.get('STEMS', GEN + '/FAMILY_STEMS2.tsv'); CLASSES = os.environ.get('CLASSES', GEN + '/t5/CLASSES.tsv')
KIT, ROWSF = sys.argv[1], sys.argv[2]
OUT = os.path.join(os.environ.get('FABLE_KITS_OUT', S + '/codex_review/kits'), KIT); WORK = os.path.join(GEN, 'kitwork', KIT)
BASIS = 'generated:link-only'
import gzip, hashlib
sys.path.insert(0, os.path.join(W, 'tools/decomp_pipeline/linux_lane/lane_tools/symbol_map')); os.environ.setdefault('REPO', W)
import match_bytes as MB
RIMG = MB.Img(os.environ['FABLE_EXE'])
CAT = {}
for _l in gzip.open(os.environ.get('STARTS_GZ', S + '/symmap_in/starts.tsv.gz'), 'rt'):
    _p = _l.split('\t')
    if len(_p) >= 3 and _p[2] == 'function': CAT[_p[0]] = int(_p[1])
def bhash(a):
    n = CAT.get(a)
    if not n: return None, None
    return hashlib.sha1(MB.mask(RIMG, int(a, 16), n)[0]).hexdigest()[:16], n
os.chdir(W)
sys.path.insert(0, os.path.join(G.LT, 'naming_batch')); import census_pairs as CP
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def die(m): print('GEN_KIT_STOP', m); sys.exit(1)
if sh(['git', 'status', '--porcelain', '--', 'rebuild']).stdout.strip(): die('worktree not clean under rebuild/')
if sh(['git', 'merge-base', '--is-ancestor', 'eda20beeb4', 'HEAD']).returncode: die('base older than eda20beeb4 (no generated_linkonly in the tracker)')
BASE = sh(['git', 'rev-parse', '--short=10', 'HEAD']).stdout.strip()
ent = CP.catalog(W)
cand = {r['address']: r for r in csv.DictReader(open(S + '/gen1/CANDIDATES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
klass = {r['address']: r for r in csv.DictReader(open(CLASSES), delimiter='\t', quoting=csv.QUOTE_NONE)}
stems = {}       # (family, body_hash, size) -> line of the reviewed body-hash table
for l in open(STEMS).read().splitlines():
    if l.startswith('#') or l.startswith('family\t'): continue
    f = l.split('\t')
    stems[(f[0], f[1], int(f[2]))] = dict(stem=f[6], basis=f[7], tkeys=f[5], classes=f[4])
NOSTEM = ('AGENT', 'HELD', 'NEEDS_STEM', 'NEEDS_RULING', '')
rows = [x.strip().lower() for x in open(ROWSF).read().split() if re.fullmatch(r'[0-9a-fA-F]{8}', x.strip())]
# in-flight first (common brief: before you stage, write every address you will edit)
inf = os.environ.get('INFLIGHT', S + '/p7_inflight/GEN1.txt'); have = set(open(inf).read().split()) if os.path.exists(inf) else set()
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
ROWNOTES = collections.defaultdict(list)   # GEN3: address -> extra note lines (e.g. EXTRA_RULES fca37aa2b9: a self-contradicting sandwich)
if os.path.exists(os.path.join(GEN, 'ROW_NOTES.tsv')):
    for _l in open(os.path.join(GEN, 'ROW_NOTES.tsv')).read().splitlines():
        if _l.strip() and not _l.startswith('#'): _a, _n = _l.split('\t', 1); ROWNOTES[_a.strip().lower()].append(_n.strip())
def tmpl_note(st, kr):
    """the template-member lines of the note (amendment 2026-12-21, rulings 35870614a5 Q1 / Q2)"""
    s = ''
    tk = st['basis'].split('template=', 1)[1] if 'template=' in st['basis'] else ''
    if tk:
        keys = tk.split('|')
        if len(keys) == 1:
            if '::' in keys[0]:
                s += '//   The body is an instance of %s<T>::%s (masked bytes equal to its named rows); T not determinable.\n' % tuple(keys[0].split('::', 1))
            else:
                s += '//   The body is an instance of the function template %s (masked bytes and callees equal to its named rows); T not determinable.\n' % keys[0].replace('<CIntelligentPointer>', '(CIntelligentPointer<T>, CIntelligentPointer<T>)')
        else:
            s += ('//   The body equals several template members (%s; * = matched only through descriptive rows); the member and\n'
                  '//   its T are not determinable. No exe reference reaches this address.\n') % ', '.join(keys)
    nb = [x for x in kr.get('flags', '').split(' ; ') if x.startswith('run_neighbour ')]
    if nb: s += '//   Neighbour (not a witness, B batch 3 / Q2): %s.\n' % nb[0][len('run_neighbour '):][:100]
    for ln in ROWNOTES.get(kr.get('address', ''), []): s += '//   %s\n' % ln   # GEN3: per-row note lines ($GEN/ROW_NOTES.tsv, main-directed)
    return s
def note_text(r, stem, k, cls, new_ident, st, kr):
    s = ('// Name: %s is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was\n'
         '//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes\n'
         '//   <stem>_<address>; the stem (%s) says what the body does. descriptive_names.tsv basis %s; later evidence replaces it.\n' % (new_ident, stem, st['basis']))
    s += tmpl_note(st, kr)
    if k in ('member', 'vmember', 'smember'):
        s += '//   The class token %s is a pre-existing stand-in, kept because renaming it would move other symbols.\n' % cls
    return s
for a in rows:
    r = cand.get(a)
    if not r: left.append((a, '-', 'not in CANDIDATES.tsv')); continue
    if a in pause: left.append((a, r['self'], 'address in a pause file')); continue
    kr = klass.get(a)
    if not kr: left.append((a, r['self'], 'no step 1 class')); continue
    if not (kr['class'] in ('i', 'GX') or (kr['class'] in ('T', 'Q') and kr['sub'] == 'iii')):
        left.append((a, r['self'], 'step 1 class %s/%s is not generatable (agent list / held)' % (kr['class'], kr['sub']))); continue
    bh, bn = bhash(a)
    st = stems.get((r['self'], bh, bn))
    if not st: left.append((a, r['self'], 'body hash %s size %s not in the reviewed table' % (bh, bn))); continue
    if st['stem'] in NOSTEM or st['stem'].startswith(('_', '(')): left.append((a, r['self'], 'table line has no generator stem (%s)' % st['stem'])); continue
    if kr['class'] in ('T', 'Q') and 'template=' not in st['basis']: left.append((a, r['self'], 'template row on a non-template table line')); continue
    k, ident, cls = demangle_parts(r['self'])
    rcl = sorted(set(x.split('@')[0] for x in r['vft_slots'].split(';') if x))
    tmpl = 'template=' in st['basis']
    stem = (rcl[0].replace('::', '_') + '_' + st['stem']) if len(rcl) == 1 and k not in ('ctor', 'dtor', 'op') and not tmpl else st['stem']
    if k in ('ctor', 'dtor', 'op'): left.append((a, r['self'], 'class-rename path is off (amendment 2026-12-21)')); continue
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
    nt = note_text(r, stem, k, cls, new, st, kr)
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
                   kind=k, cls=cls, family=r['self'], basis=st['basis'], dbasis=st['basis'], refs=r['refs'], rcl=rcl, tnote=tmpl_note(st, kr), bh=bh)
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
    ev = ('class from the RTTI vftable owner %s; ' % p['rcl'][0]) if len(p['rcl']) == 1 and 'template=' not in p['basis'] else 'class-less stem; '
    if p['tnote']: ev += ' '.join(x.strip('/ ').strip() for x in p['tnote'].splitlines()) + ' '
    return ('generated link-only stand-in, insufficient naming evidence (no PDB set, symbol map, RTTI, string or SDK name; RP1 R9). Stem %s: %s. '
            '%swas the shared stand-in %s; generated %s; exe reference: %s' % (p['stem'], p['basis'], ev, p['old'], what, p['refs'] or 'none'))
with open(os.path.join(OUT, 'DESCRIPTIVE.tsv'), 'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(ok_rows): f.write('\t'.join(['add', a, plan[a]['new'], plan[a]['dbasis'], dnote(plan[a]).replace('\t', ' ')]) + '\n')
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
        for a in sorted(ok_rows): f.write('%s\t%s\t%s\t%s\n' % (a, plan[a]['new'], plan[a]['dbasis'], 'kit check'))
    sl = open('rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().rstrip('\n').split('\n')
    sl = ['\t'.join([q.split('\t')[0], plan[q.split('\t')[0]]['new']] + q.split('\t')[2:3] + [plan[q.split('\t')[0]]['new']]) if q.split('\t')[0] in ok_rows else q for q in sl]
    open('rebuild/oracles/self_symbols.tsv', 'w', encoding='utf-8').write('\n'.join(sl) + '\n')
    sh(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', WORK + '/trk_after', '--dump-rec', WORK + '/after.json'], check=True)
finally:
    for p_, b_ in keep.items(): open(p_, 'wb').write(b_)
aft = json.load(open(WORK + '/after.json')); stv = lambda d, x: (d.get(x) or {}).get('status', '-')
mv = {x: (stv(base, x), stv(aft, x)) for x in set(base) | set(aft) if stv(base, x) != stv(aft, x)}
# GEN3: side-effect moves. A row outside the kit whose self is one of the kit's old stand-in spellings becomes that spelling's last
# definer and moves standin -> agree_unverified (its collision is cleared). Those are expected: listed in EXPECTED_MOVES and the README.
olds = {plan[a]['old'] for a in ok_rows}
side = {x: mv[x] for x in mv if x not in ok_rows and mv[x] == ('standin', 'agree_unverified') and (base.get(x) or {}).get('self_leaf') in olds}
pred.update(side)
badk = [a for a in ok_rows if (base.get(a) or {}).get('status') == 'agree_unverified']
if badk: die('kit rows already agree_unverified at the base (no collision left, out of scope): %s' % badk[:6])
bad = [(x, mv.get(x), pred.get(x)) for x in sorted(set(mv) | set(pred)) if mv.get(x) != pred.get(x)]
with open(os.path.join(OUT, 'EXPECTED_MOVES.tsv'), 'w') as f:
    f.write('address\tfrom\tto\n'); f.write(''.join('%s\t%s\t%s\n' % (x, fr, to) for x, (fr, to) in sorted(pred.items())))
if bad: die('tracker check differs from the prediction: %s' % bad[:5])
# README
fam = collections.Counter(plan[a]['family'] for a in ok_rows); shp = collections.Counter(plan[a]['shape'] for a in ok_rows)
L_all = left + [(l[0], l[2], 'respell_batch: ' + l[-1]) for l in rb_left]
lines = ['# %s: %d generated link-only stand-in names (`<stem>_<addr>`) for addresses with no name evidence; each was one of many rows sharing a stand-in spelling' % (KIT, len(ok_rows)), '',
         ('GEN2 pilot of the generated-names tool, body-hash stems and template-member classes (amendment 2026-12-21; rulings 35870614a5) (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence"). '
          'Built with `gen_kit2.py` (GEN2 scratch tool) over `respell_batch.py prep / build` at %s. **REVIEW** (replaces the held GEN_PILOT_1).' % BASE) if KIT.startswith('GEN_PILOT') else
         ('GEN3 batch of the generated-names tool, the pattern of GEN_PILOT_2 (landed 01082ec962) (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence", '
          'the 2026-12-21 amendment, rulings 35870614a5 Q1-Q4 and "a callee can fix T"). Rows re-classified at HEAD after the last census refresh (%s), before the build; stems from the main-reviewed body-hash table. '
          'Built with `gen_kit2.py` (GEN2 / GEN3 scratch tool) over `respell_batch.py prep / build` at %s.' % (os.environ.get('GEN_CLASSIFIED_AT', '?'), BASE)), '',
         '**Problem.** Each self was a stand-in spelling shared by many rows at different addresses (link-first group 1 collision: LNK2005, or callers bound to another body). '
         'RP1 found no name evidence for any of these addresses (recipe R9: no PDB set, symbol map, RTTI, string or SDK name), and none has a landed binder of its spelling. '
         'GEN2 step 1 compared every body (masked, catalog size, callees checked) with every Ego_r / FableWin function and every named retail row: '
         'rows whose body is a known template member X<T>::m with T not determinable take the member as stem and basis `generated:link-only:template=X::m` '
         '(several keys: all listed, `*` = descriptive-only); rows where a caller, binder, typed member, same-instance run or a callee whose landed source names the instance fixes T went to the agent list; deleting destructors are held.', '',
         '**Edit.** Identifier tokens of code only (never comments or strings): the free / C function name, or the member name (the class token, a pre-existing stand-in, is kept: '
         'renaming it would move other symbols), becomes `<stem>_<addr>`. Stems come from the main-reviewed FAMILY_STEMS.tsv, keyed on (family, masked-body hash, size): behavioural stems for bodies with no template match, the member name for template-member bodies. '
         'Each row source gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence, generated link-only); tests that spell the old identifier are respelt the same way.', '',
         '**Proof.** Per row, before the kit: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object '
         '(GEN1 step 3 probe: byte-identical for every symbol shape). respell_batch then proves each row again (objeq_rename, RENAME.tsv).', '',
         '**Rows (%d).** Shapes: %s.' % (len(ok_rows), ', '.join('%s %d' % kv for kv in sorted(shp.items()))), '']
for a in sorted(ok_rows):
    p = plan[a]; lines.append('- 0x%s `%s` -> `%s` (%s; family `%s`)' % (a.upper(), p['old'], p['new'], p['shape'], p['stem']))
lines += ['', '**Families.** ' + '; '.join('`%s` x%d' % kv for kv in fam.most_common()) + '. Each family keeps its other definers; this kit reads "definers reduced", not "cleared".', '',
          '**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only` (template rows: `generated:link-only:template=...`) (the tracker counts these as `generated_linkonly`, apart from proven and hand descriptive names, eda20beeb4). '
          'No spelling is in a PDB name set or the symbol map; tier A / C names always win and replace these when evidence turns up.', '',
          '**Moves.** EXPECTED_MOVES.tsv: %d rows -> generated_linkonly%s (predicted, and checked with the tracker on the worktree with the kit\'s lines applied).' % (len(pred) - len(side), (', plus %d side-effect moves standin -> agree_unverified' % len(side)) if side else ''), '',
          ('**Side-effect moves.** %s: each was the last other definer of a stand-in spelling this kit leaves, so the tracker moves it standin -> agree_unverified (the collision is cleared; the row keeps its spelling).' % ', '.join('0x%s `%s`' % (x.upper(), (base.get(x) or {}).get('self_leaf', '-')) for x in sorted(side))) if side else '',
          ('**No move.** %s: the self respells, but the tracker status stays because callers still bind other spellings of the address (it leaves the shared stand-in spelling; those bindings are agent work).' % ', '.join('0x%s (%s)' % (a.upper(), (base.get(a) or {}).get('status', '-')) for a in sorted(set(ok_rows) - set(pred) - set(side)))) if set(ok_rows) - set(pred) - set(side) else '',
          '**Left.** %d (LEFT.tsv%s).' % (len(L_all), '; GEN_LEFT.tsv has the generator\'s own refusals' if left else ''), '',
          '## Landing',
          '- Queue subject: `land: %d generated link-only stand-in names (<stem>_<addr>) for addresses with no name evidence, each one of a shared stand-in spelling (%s), %d rows, %d tracker moves to generated_linkonly%s (GEN kit %s)`' % (len(ok_rows), ', '.join(sorted({plan[a]['stem'] for a in ok_rows}))[:200], len(ok_rows), len(pred) - len(side), (' and %d side-effect moves to agree_unverified' % len(side)) if side else '', KIT),
          '- Body: `Owner 2026-12-21 "Allow generated names": rows with no name evidence (RP1 R9) that shared one stand-in spelling each take <stem>_<addr>, the stem from the reviewed FAMILY_STEMS.tsv. Identifier-only edits (function or member name), objeq_rename PASS per row on the whole object; descriptive_names basis generated:link-only; the tracker counts them as generated_linkonly. Built at %s.`' % BASE, '']
open(os.path.join(OUT, 'README.md'), 'w').write('\n'.join(lines))
with open(os.path.join(OUT, 'GEN_LEFT.tsv'), 'w') as f:
    f.write('address\tself\treason\n'); f.write(''.join('\t'.join(x) + '\n' for x in left))
# GEN2 findings (main 2026-12-21: record the held deleting-destructor result and the generator's refusals in the kit FINDINGS)
fx = os.path.join(GEN, 'FINDINGS_EXTRA.tsv')
with open(os.path.join(OUT, 'FINDINGS.tsv'), 'a') as f:
    if os.path.exists(fx): f.write(''.join(l + '\n' for l in open(fx).read().splitlines() if l.strip()))
    for x in left: f.write('%s\tGEN2\tleft out\t%s (self %s)\n' % (x[0], x[2].replace('\t', ' '), x[1]))
# _work out of the kit
if os.path.exists(os.path.join(WORK, '_work')): shutil.rmtree(os.path.join(WORK, '_work'))
shutil.move(os.path.join(OUT, '_work'), os.path.join(WORK, '_work'))
# in-flight: keep only the rows the kit carries
keepset = set(ok_rows); cur = open(inf).read().split()
open(inf, 'w').write(''.join(x + '\n' for x in cur if x in keepset or x not in set(rows) | {l[0] for l in left}))
print('GEN_KIT_DONE %s rows %d left %d (generator %d, respell_batch %d) moves %d base %s' % (KIT, len(ok_rows), len(L_all), len(left), len(rb_left), len(pred), BASE))
