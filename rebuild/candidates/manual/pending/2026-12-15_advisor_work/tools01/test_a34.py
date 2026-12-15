#!/usr/bin/env python3
"""test_a34.py <patched tools/decomp_pipeline dir> <census cache> : tests of the A3.4 lander patch (record_bindings / second_target /
funclet_pairs). Run from the repo root (lane env sourced for the funclet part: FABLE_EXE, wine toolchain). Prints TEST_A34_OK.
  1. reloc_identity.STANDIN equals naming_status.STANDIN (the copy must not drift)
  2. record_bindings on a scratch copy of the table: a new symbol is written; a pair already there is skipped; an external
     non-placeholder name at a second target is refused (negative control); `_$E2`, `?$S1@...`, `?A0x`, `??_7T@@6B@`, `??1Q@@` at a
     second target are written and flagged; a C static proven by the object (storage class 3) is written and flagged
  3. today's landed rows: second_target over every census pair of every catalog row (current table). No pair of a row landed by the
     2026-12-14 pass 33 row kits or the follow-on kits is refused; the refused set is listed (the t03 callee-identity audit input)
  4. funclet pairs: verify_and_land.funclet_pairs on freshly compiled EH funclet rows equals the census cache's funclet lines"""
import sys, os, re, csv, glob, shutil, tempfile, hashlib, importlib, collections
PATCH, CACHE = sys.argv[1:3]
sys.path.insert(0, PATCH); sys.dont_write_bytecode = True
R = os.getcwd(); ok = True
def chk(name, cond, extra=''):
    global ok; ok &= bool(cond); print('OK  ' if cond else 'FAIL', name, extra)
import reloc_identity as RI
sys.path.insert(1, os.path.join(R, 'tools/decomp_pipeline')); import naming_status as NS
chk('1 STANDIN copy equals naming_status.STANDIN', RI.STANDIN.pattern == NS.STANDIN.pattern)
# 2. record_bindings on a scratch root
T = tempfile.mkdtemp(dir=os.environ.get('S', None)); os.makedirs(T + '/rebuild/oracles')
shutil.copy('rebuild/oracles/reloc_bindings.tsv', T + '/rebuild/oracles/reloc_bindings.tsv')
for f in ('compiler_local_pairs.tsv', 'auto-re-candidates.tsv'): shutil.copy('rebuild/oracles/' + f, T + '/rebuild/oracles/' + f)
tab = [l.split('\t') for l in open(T + '/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
ext = next(s for s, t, w in tab if s.startswith('?') and '@@Q' in s and not RI.STANDIN.search(s) and not RI.PER_TU.search(s) and not RI.SINGLE_LETTER.search(s))
ext_t = int(next(t for s, t, w in tab if s == ext), 16)
e2 = [s for s, t, w in tab if s == '_$E2']; e2_t = {int(t, 16) for s, t, w in tab if s == '_$E2'}
vt = next((s for s, t, w in tab if s.startswith('??_7') and RI.STANDIN.search(s)), None)
cases = [('?ZzNewSymbolForTest@CTest@@QAEXXZ', 0x00400000, None, 'written'),
         (ext, ext_t, None, 'skipped'),
         (ext, ext_t + 0x10, None, 'refused'),
         ('_$E2', max(e2_t) + 0x10, None, 'flagged'),
         ('?$S1@?1??Foo@CTest@@QAEXXZ@4IA', 0x01400000, None, 'written'),
         ('??1Q@@QAE@XZ', 0x00400010, None, 'written'), ('??1Q@@QAE@XZ', 0x00400020, None, 'flagged')]
if vt: cases.append((vt, 0x01200000, None, 'flagged'))
anon = next((s for s, t, w in tab if '?A0x' in s), None)
if anon: cases.append((anon, 0x01300000, None, 'flagged'))
RI._TARGETS = None; RI._BINDINGS = None
for sym, t, obj, want in cases:
    w, f, r = RI.record_bindings(T, '00401000', [(sym, t)], obj)
    got = 'refused' if r else ('flagged' if f else ('written' if w else 'skipped'))
    chk(f'2 record {sym[:50]} @{t:08x}', got == want, f'got {got}, want {want}')
# a C static proven by an object: compile-free, use any census-era object that defines a storage-class-3 data symbol, if given
so = os.environ.get('A34_STATIC_OBJ', '')
if so and os.path.exists(so):
    _, syms = RI.coff_read(so); st = next((v['name'] for v in syms.values() if v['cls'] == 3 and v['sec'] > 0 and v['name'].startswith('_') and not v['name'].startswith(('_$', '__'))), None)
    if st:
        RI.record_bindings(T, '00401000', [(st, 0x01500000)], so)
        w, f, r = RI.record_bindings(T, '00401000', [(st, 0x01500010)], so)
        chk(f'2 static {st} at a second target with its object', bool(f) and not r, f'flagged {f} refused {r}')
        w, f, r = RI.record_bindings(T, '00401000', [(st, 0x01500020)], None)
        chk(f'2 static {st} at a second target without an object (refused: linkage unproven)', bool(r))
shutil.rmtree(T)
# 3. today's landed rows
RI._TARGETS = None; RI._BINDINGS = None
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
recent = set()
for f in glob.glob('rebuild/candidates/manual/pending/2026-12-14_pass33_rows/g*/rows.txt') + glob.glob('rebuild/candidates/manual/pending/2026-12-14_naming_followon/*/ROWS.txt'):
    recent |= set(open(f).read().split())
for f in glob.glob('rebuild/candidates/manual/pending/2026-12-14_pass33_rows/g*/OWNERS.tsv'):
    recent |= {l.split('\t')[0] for l in open(f).read().splitlines()[1:] if l.strip()}
refused = collections.defaultdict(set); flag = collections.Counter(); n = 0
for a, kv in ent.items():
    try: h = hashlib.sha1(open('rebuild/src/compiled/' + kv['Source'], 'rb').read()).hexdigest()
    except OSError: continue
    p = f'{CACHE}/{a}.{h}.tsv'
    if not os.path.exists(p): continue
    for l in open(p).read().splitlines()[1:]:
        s, t = l.split('\t')[:2]; n += 1; v = RI.second_target(R, s, int(t, 16))
        if v == 'refuse': refused[(s, t)].add(a)
        elif v: flag[v] += 1
rr = {a for v in refused.values() for a in v}
print(f'   census pairs {n}; refused pairs {len(refused)} over {len(rr)} rows; flagged {dict(flag)} (no objects here: static data reads as refused)')
chk('3 no row of the 2026-12-14 pass 33 / follow-on kits is refused', not (rr & recent), ' '.join(sorted(rr & recent)))
out = os.environ.get('A34_REFUSED_OUT')
if out: open(out, 'w').write('symbol\ttarget\tbinders\n' + ''.join(f'{s}\t{t}\t{",".join(sorted(b))}\n' for (s, t), b in sorted(refused.items())))
# 4. funclet pairs
fl = os.environ.get('A34_FUNCLET_OBJS')   # file: addr <TAB> object (EH funclet rows compiled by the census worker, FID_KEEP)
if fl and os.path.exists(fl):
    import verify_and_land as V
    cat = {l.split('\t')[0].lower(): l.split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]}
    m = 0
    for l in open(fl).read().splitlines():
        a, leaf, o = l.split('\t'); src = open('rebuild/src/compiled/' + ent[a]['Source']).read()
        fo = re.search(r"funclet block offset (0x[0-9a-fA-F]+|\d+)", src)
        if not fo: continue
        retail = bytes.fromhex(cat[a][3]); h = hashlib.sha1(open('rebuild/src/compiled/' + ent[a]['Source'], 'rb').read()).hexdigest()
        want = sorted(tuple(x.split('\t')[:2]) for x in open(f'{CACHE}/{a}.{h}.tsv').read().splitlines()[1:])
        got = sorted(set((s, '%08x' % t) for _, _, s, t in V.funclet_pairs(o, a, retail, int(fo.group(1), 0), None)))
        chk(f'4 funclet pairs {a}', got == want, f'{len(got)} v {len(want)}'); m += 1
    chk('4 at least one funclet row read', m > 0)
print('TEST_A34_OK' if ok else 'TEST_A34_FAIL'); sys.exit(0 if ok else 1)
