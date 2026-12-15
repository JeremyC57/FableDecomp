# nw.py <worktree> <cache> <libproof.tsv> <real_rec.json> <troot> <outdir>
# Object truth -> (1) LANDED_STATE.tsv (2) an object-truth binding table + self symbols written into <troot>, the tracker run there
# (naming_status.py --dump-rec), and NAMING_WORK.tsv / TRACKER_DIFF.tsv / naming summary json.
import sys, os, re, json, hashlib, collections, subprocess
WT, CACHE, LIBP, REAL, TROOT, OUT = sys.argv[1:7]; os.makedirs(OUT, exist_ok=True)
sys.path.insert(0, WT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
import naming_status as NS
AN = re.compile(r"\?A0x[0-9a-f]{8}")
def N(s): return AN.sub("?A0x", s)
ps = open(WT + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
cat = {}
for l in open(WT + "/rebuild/oracles/auto-re-candidates.tsv").read().splitlines()[1:]:
    q = l.split("\t", 3); cat[q[0].lower()] = q[1] if len(q) > 1 else ''
lib = {}
if os.path.exists(LIBP):
    for l in open(LIBP).read().splitlines():
        x = l.split('\t'); lib[x[0]] = (x[1], x[2] if len(x) > 2 else '')
OK = ("MATCH", "RELOCATION_MATCH")
VL = {}   # authoritative regrade (real verify_and_land, behaviour test included) of the rows the census could not read
_vp = os.environ['S'] + '/census/vl/grade.log'
if os.path.exists(_vp):
    for l in open(_vp).read().splitlines():
        m = re.match(r'^([0-9a-f]{8}) +((?:MATCH|RELOCATION_MATCH|DIFFER|SRC_FAIL|NO_|LEAF|OBJDUMP|RELOC_IDENTITY)\S*) +(\S+)', l)
        if m: VL[m.group(1)] = m.group(2) + ' ' + m.group(3)
row = {}; P = collections.defaultdict(set)   # (sym, tgt) -> binders
selfs = {}; fsel = set()
for a, kv in sorted(ent.items()):
    src = "rebuild/src/compiled/" + kv["Source"]
    try: h = hashlib.sha1(open(WT + '/' + src, 'rb').read()).hexdigest()
    except OSError: row[a] = dict(grade='NO_SOURCE', kind='', note='source file missing', self='', src=src); continue
    cp = f'{CACHE}/{a}.{h}.tsv'
    if not os.path.exists(cp): row[a] = dict(grade='NOT_RUN', kind='', note='', self='', src=src); continue
    L = open(cp).read().splitlines(); f = (L[0].split('\t') + [''] * 5)[:5]; st, kind, note, sf = f[1], f[2], f[3], f[4]
    if st == 'LIBRARY':
        g, why = lib.get(a, ('LIBRARY_UNVERIFIED', 'library proof not run'))
        if g == 'LIBRARY_MISMATCH' and ('not in any library directory' in why or 'not under FABLE_THIRDPARTY' in why): g = 'LIBRARY_UNPROVEN_LANE'
        row[a] = dict(grade=g, kind=kind, note=why, self='', src=src); continue
    g = st.split('(')[0] if st.startswith('DIFFER') else st
    if g.startswith('NO_OBJECT'): g = 'NO_OBJECT'
    if a in VL: note = (note + ';' if note else '') + 'vland --recheck-landed: ' + VL[a]
    row[a] = dict(grade=st, kind=kind, note=note, self=sf, src=src)
    if st in OK and 'RELOC_UNCHECKED' not in note:
        for l in L[1:]:
            s, t = l.split('\t'); P[(s, t)].add(a)
    if st in OK and sf and kind != 'F': selfs[a] = sf
    if st in OK and kind == 'F': fsel.add(a)
# ---- anonymous-namespace hashes: ?A0x<hash> hashes the build path, so a census spelling carries the census work path's hash.
# Map each census spelling to the committed spelling with the same normalised (symbol, target) (table, then self_symbols,
# then descriptive_names); a spelling with no committed twin keeps its census hash (counted as anon_census_hash).
canon = {}
for l in open(WT + '/rebuild/oracles/reloc_bindings.tsv', errors='replace').read().splitlines()[1:]:
    x = l.split('\t')
    if len(x) > 1 and AN.search(x[0]): canon.setdefault((N(x[0]), x[1]), x[0])
for l in open(WT + '/rebuild/oracles/self_symbols.tsv', errors='replace').read().splitlines()[1:]:
    x = l.split('\t')
    if len(x) > 1 and AN.search(x[1]): canon.setdefault((N(x[1]), x[0].lower()), x[1])
for l in open(WT + '/rebuild/oracles/descriptive_names.tsv', errors='replace').read().splitlines()[1:]:
    x = l.split('\t')
    if len(x) > 1 and AN.search(x[1]): canon.setdefault((N(x[1]), x[0].strip().lower().replace('0x', '').zfill(8)), x[1].strip())
anon_mapped = anon_kept = 0
def C_(s, t):
    global anon_mapped, anon_kept
    if not AN.search(s): return s
    c = canon.get((N(s), t))
    if c: anon_mapped += 1; return c
    anon_kept += 1; return s
P2 = collections.defaultdict(set)
for (s, t), bs in P.items(): P2[(C_(s, t), t)] |= bs
P = P2
selfs = {a: C_(s, a) for a, s in selfs.items()}
for a in row:
    if row[a].get('self'): row[a]['self'] = C_(row[a]['self'], a)
# ---- LANDED_STATE.tsv
man = {}
for l in open(WT + '/rebuild/manifest/functions.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    x = l.split('\t'); man[x[0].lower()] = x[1] if len(x) > 1 else ''
SB = dict(l.split('\t') for l in open(os.environ['S'] + '/census/sweep_base.tsv').read().splitlines() if l)
ls = ['address\tgrade\tmatches_with\tfunclet\tsource\tself_symbol\tnote']
for a in sorted(row):
    r = row[a]; mw = '-'
    if r['note'].startswith('SWEEP'):
        mw = r['grade'] + ' with ' + r['note'].split(';')[0][6:] + ' (verify_and_land sweep; neither source nor catalog carries it)'; r['grade'] = SB.get(a, 'DIFFER') + ' as catalogued'
    elif r['note'].startswith('FUNCLET_PROBE'):
        mw = r['grade'] + ' as an EH funclet slice (masked compare, offset searched)'
        r['grade'] = (VL.get(a, 'DIFFER').split(' ')[0]) + ' as catalogued'
    ls.append(f"{a}\t{r['grade']}\t{mw}\t{'y' if r['kind'] == 'F' else 'n'}\t{r['src']}\t{r['self']}\t{r['note']}")
open(OUT + '/LANDED_STATE.tsv', 'w').write('\n'.join(ls) + '\n')
# ---- object-truth table + self symbols in TROOT
tl = ['symbol\ttarget\taddress']
for (s, t), bs in sorted(P.items()):
    for b in sorted(bs): tl.append(f'{s}\t{t}\t{b}')
open(TROOT + '/rebuild/oracles/reloc_bindings.tsv', 'w').write('\n'.join(tl) + '\n')
ss = ['address\tsymbol\tstatus\tleaf_given']
realself = {}
for l in open(WT + '/rebuild/oracles/self_symbols.tsv', errors='replace').read().splitlines()[1:]:
    x = l.split('\t'); realself[x[0].lower()] = l
for a in sorted(row):
    r = row[a]
    if a in selfs: ss.append(f"{a}\t{selfs[a]}\t{r['grade']}\t")
    elif a in fsel and a in realself: ss.append(realself[a])   # EH funclet: the tracker reads the parent's measured leaf; kept as committed
    elif r['grade'].startswith('LIBRARY'): ss.append(f"{a}\t\t{r['grade']}\t")
open(TROOT + '/rebuild/oracles/self_symbols.tsv', 'w').write('\n'.join(ss) + '\n')
subprocess.run(['python3', TROOT + '/tools/decomp_pipeline/naming_status.py', '--out', OUT + '/_trk_obj', '--dump-rec', OUT + '/_obj_rec.json'], cwd=TROOT, check=True, stdout=open(OUT + '/_trk_obj.log', 'w'), stderr=subprocess.STDOUT)
orec = json.load(open(OUT + '/_obj_rec.json')); rrec = json.load(open(REAL))
# ---- spelling classes
os.chdir(WT)
pdb = NS.pdb_names(); psets = NS.pdb_sets()
descr = {}
for l in open(WT + '/rebuild/oracles/descriptive_names.tsv', encoding='utf-8').read().splitlines()[1:]:
    x = l.split('\t')
    if len(x) > 1 and x[0].strip(): descr[x[0].strip().lower().replace('0x', '').zfill(8)] = x[1].strip()
pfx = collections.defaultdict(list)
for n in pdb:
    if n.startswith('?') and '@@' in n: pfx[n.split('@@')[0]].append(n)
TB = [l.split('\t') for l in open(WT + '/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
tkeys = set((N(NS.norm(s)), t) for s, t, w in TB)
def sclass(s, t):
    s2 = NS.norm(s)
    if s2 in pdb: return 'pdb:' + '+'.join(sorted(psets.get(s2, ())))
    if descr.get(t) == s2: return 'descriptive'
    if NS.STANDIN.search(s2) or NS.address_standin(s2, t): return 'placeholder'
    vb = NS.vft_basis(s2, t) if hasattr(NS, 'vft_basis') else None   # tools02: a ??_7 is classed by its class (owner 2026-12-15, PLAN3 decision 4)
    if vb in ('rtti', 'pdb_class'): return 'pdb:vft_' + vb
    if vb == 'descriptive': return 'descriptive'
    if vb in ('rtti_other', 'unverified'): return 'unverified'
    if NS.is_std(s2) or (s2.startswith('?') and s2 == NS.lib_proven_at(t)): return 'compiler_std'
    return 'unverified'
by_t = collections.defaultdict(lambda: collections.defaultdict(set))
for (s, t), bs in P.items(): by_t[t][NS.norm(s)] |= bs
for a, s in selfs.items(): by_t[a][NS.norm(s)].add('self')
FR = set(a for a, r in row.items() if r['kind'] == 'F')
nw = ['address\tobject_status\ttracker_status\tspelling\tclass\tin_table\tn_binders\tonly_funclet_binders\tbinders\tpdb_same_scope_names']
cls_n = collections.Counter(); never = collections.Counter(); never_addr = set()
for t in sorted(by_t):
    o = orec.get(t, {}).get('status', '-'); r = rrec.get(t, {}).get('status', '-')
    for s in sorted(by_t[t]):
        bs = by_t[t][s]; c = sclass(s, t); cls_n[c.split(':')[0]] += 1
        rows_ = sorted(b for b in bs if b != 'self')
        intab = '-' if not rows_ else ('y' if (N(s), t) in tkeys else 'n')
        if intab == 'n': never[c.split(':')[0]] += 1; never_addr.add(t)
        cand = ''
        if not c.startswith('pdb') and s.startswith('?') and '@@' in s:
            ps_ = sorted(pfx.get(s.split('@@')[0], ())); cand = (f'{len(ps_)}:' + ps_[0]) if ps_ else ''
        nw.append(f"{t}\t{o}\t{r}\t{s}\t{c}\t{intab}\t{len(rows_)}\t{'y' if rows_ and all(b in FR for b in rows_) else 'n'}\t{('self,' if 'self' in bs else '') + ','.join(rows_)}\t{cand}")
open(OUT + '/NAMING_WORK.tsv', 'w').write('\n'.join(nw) + '\n')
# ---- tracker vs object truth
td = ['address\ttracker_status\tobject_status\ttracker_spellings\tobject_spellings']
dc = collections.Counter()
for t in sorted(set(orec) | set(rrec)):
    o = orec.get(t, {}); r = rrec.get(t, {})
    if o.get('status') != r.get('status'):
        dc[(r.get('status', '-'), o.get('status', '-'))] += 1
        td.append(f"{t}\t{r.get('status', '-')}\t{o.get('status', '-')}\t{r.get('spellings', '')[:400]}\t{o.get('spellings', '')[:400]}")
open(OUT + '/TRACKER_DIFF.tsv', 'w').write('\n'.join(td) + '\n')
# ---- summary
ost = collections.Counter(v.get('status') for v in orec.values()); rst = collections.Counter(v.get('status') for v in rrec.values())
summ = dict(grades=collections.Counter(r['grade'].split('(')[0] for r in row.values()), object_status=ost, tracker_status=rst,
            spelling_classes=cls_n, never_recorded_spellings=never, never_recorded_addresses=len(never_addr),
            tracker_diff=sorted(([f, t, n] for (f, t), n in dc.items()), key=lambda x: -x[2]), pairs=len(P), selfs=len(selfs), anon_mapped=anon_mapped, anon_census_hash=anon_kept)
json.dump(summ, open(OUT + '/_summary.json', 'w'), indent=1)
print(json.dumps({k: v for k, v in summ.items() if k != 'tracker_diff'}, indent=None)[:3000]); print('tracker_diff', summ['tracker_diff'][:25])
