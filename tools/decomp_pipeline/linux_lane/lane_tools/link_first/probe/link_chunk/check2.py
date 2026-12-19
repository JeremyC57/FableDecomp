#!/usr/bin/env python3
"""check2.py: main's four checks on the D2 / D3 measurement (PROVE_D2.tsv, D2D3_COPIES.tsv) and the naming decisions.
1. corrected pass: `inline` counts only when the copy is no longer defined, or the home is not strong (a strong home plus a pick-any
   copy is LNK2005, linktest.py); else `needs_home_change` (the home becomes a header opt-in + thin row, as P1_FB310)
2. census split of every copy: does the copy row's leaf reference the symbol, and at which retail address (home / other / none)
3. (decisions) accuracy per basis is in the name sample; here: ICF flag = the target is reached by 2+ distinct spellings in the census
4. coverage: headers behind def_not_in_row_source; copy rows that are Option S parents or booked emitters left out of the yield
Writes CHECK2.tsv (per copy) and prints the tables. Env: FABLE_ROOT, LC."""
import os, sys, csv, re, json, glob, collections
ROOT = os.environ['FABLE_ROOT']; LC = os.environ['LC']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5'); sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/autoport')
os.environ.setdefault('FABLE_P5_WORK', LC + '/p5w'); import autoport as AP
CI = json.load(open(LC + '/census_index.json')); RR = CI['rowref']; TG = CI['tgt']
cop = {}
for r in csv.DictReader(open(LC + '/D2D3_COPIES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): cop.setdefault((r['copy'], r['symbol']), r)
pv = collections.defaultdict(dict)
for r in csv.DictReader(open(LC + '/PROVE_D2.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): pv[(r['copy'], r['symbol'])][r['edit']] = (r['status'], r['detail'])
# exclusions: Option S parents (thin rows include them), booked emitters (PK_DEBT lines, nohome_copies)
excl = {}
for r in csv.DictReader(open(LC + '/rows.tsv'), delimiter='\t'):
    if r['kind'] == 'thin':
        for p in r['includes'].split(','): excl.setdefault(p, 'option_s_parent')
for f in glob.glob(ROOT + '/rebuild/candidates/manual/pending/*/*/PK_DEBT.tsv') + glob.glob(os.environ.get('S', '') + '/codex_review/kits/*/PK_DEBT.tsv'):
    for m in re.finditer(r'landed row 0x([0-9A-Fa-f]{8})', open(f, errors='replace').read()): excl.setdefault(m.group(1).lower(), 'pk_debt_emitter:' + f.split('/')[-2])
ent = AP.CP.catalog(ROOT)
INC = re.compile(r'(?m)^\s*#\s*include\s*"([^"]+)"')
def hdr_of(o, s):
    """the header (repo path) that defines s for row o: the row's includes, two levels"""
    q = AP.parse_sym(s) if s.startswith('?') else None
    cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', s))
    src = ROOT + '/rebuild/src/compiled/' + ent[o]['Source']; seen = set(); frontier = [src]
    for depth in range(3):
        nxt = []
        for f in frontier:
            try: t = open(f, encoding='utf-8', errors='replace').read()
            except OSError: continue
            for inc in INC.findall(t):
                for base in (os.path.dirname(f), ROOT + '/rebuild/include', ROOT + '/rebuild/src', ROOT + '/rebuild'):
                    p = os.path.normpath(os.path.join(base, inc))
                    if os.path.exists(p) and p not in seen:
                        seen.add(p); nxt.append(p)
                        if depth >= 0 and not p.endswith('.cpp'):
                            tt = open(p, encoding='utf-8', errors='replace').read()
                            if name.split('<')[0] in tt:
                                try:
                                    if AP.find_def(tt, AP.mask(tt), cls, name): return os.path.relpath(p, ROOT)
                                except Exception: pass
                        break
        frontier = nxt
    return 'not_found'
out = []; T = collections.Counter(); H = collections.Counter(); HC = collections.Counter(); homes_need = set()
for (o, s), r in cop.items():
    st = pv.get((o, s), {}); home = r['home']; cmpf = r['compare'].split(); hs = cmpf[-1][1] if cmpf and len(cmpf[-1]) == 2 else '?'
    if '-' in st: res = 'skip:' + st['-'][0]
    elif not st: res = 'not_run'
    else:
        ok = None
        for k in ('decl', 'static', 'inline'):
            x = st.get(k)
            if not x or x[0] != 'PASS': continue
            now = x[1].split('copy now ')[-1]
            if k == 'inline' and now == 'pickany' and hs == 'S': ok = ok or 'needs_home_change'; continue
            ok = k if ok in (None, 'needs_home_change') else ok
            break
        res = ('pass:' + ok) if ok and ok != 'needs_home_change' else (ok or 'fail')
        if ok == 'needs_home_change': homes_need.add(home)
    ref = RR.get(o, {}).get(s)
    cen = 'leaf_no_ref' if ref is None else ('calls_home' if ref == home else 'calls_other')
    ex = excl.get(o, '')
    if res == 'skip:def_not_in_row_source':
        h = hdr_of(o, s); H[h] += 1
    else: h = ''
    T[(r['class'], r['sub'], 'excluded' if ex else res)] += 1
    if r['sub'] == 'iii' or True: HC[(r['class'], r['sub'], cen)] += 1
    out.append((r['item'], r['class'], r['sub'], o, s, home, r['compare'], res, cen, ref or '', ex, h))
with open(LC + '/CHECK2.tsv', 'w') as f:
    f.write('item\tclass\tsub\tcopy\tsymbol\thome\tcompare\tresult\tcensus\tcensus_target\texcluded\theader\n')
    for x in out: f.write('\t'.join(x) + '\n')
print('== corrected results per copy (excluded = Option S parent or booked emitter)')
for k, v in sorted(T.items()): print(v, k)
print('homes that a strong-home inline pass would need changed:', len(homes_need))
print('== census: the copy row leaf reference to the symbol')
for k, v in sorted(HC.items()): print(v, k)
print('== headers behind def_not_in_row_source: %d copies, %d distinct headers' % (sum(H.values()), len([h for h in H if h != 'not_found'])))
for h, v in H.most_common(15): print(v, h)
print('excluded copy rows:', collections.Counter(v.split(':')[0] for v in excl.values()), 'copies hit:', sum(1 for x in out if x[10]))
