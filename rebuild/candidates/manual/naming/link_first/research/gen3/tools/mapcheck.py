#!/usr/bin/env python3
"""mapcheck.py OUTDIR (writes OUTDIR/MAPCHECK.tsv) : GEN3 brief step 5. Re-check GEN1's MAP_NAMES respell-only rows (fix_kind 'respell only', tool_ok yes) at HEAD
against the symbol-map ruling (EXTRA_RULES 2026-12-21 "the symbol map outranks the old catalog labels"): the map name of out_d1bddab846 must
be tier P1-P3 and equal GEN1's; never for a twin (another function start whose masked body at the same catalog size is identical); no
Dinkumware spelling; ??_G / ??_E deleting destructors stay held (common brief); not owned (p7_inflight except GEN1, hp, B, AGENT_ROWS);
tracker status still open and the HEAD self still the stand-in GEN1 saw."""
import os, sys, csv, gzip, json, re, hashlib, collections, glob
S = os.environ['S']; W = os.environ['W']
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); trk = json.load(open(S + '/census/out/trk/real.json'))
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function':
        try: CAT[p[0]] = int(p[1])
        except ValueError: pass
rows = [r for r in csv.DictReader(open(S + '/gen1/MAP_NAMES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE) if r['fix_kind'] == 'respell only' and r['tool_ok'] == 'yes']
want = {r['address'] for r in rows}
MAP = {}
for f in sorted(glob.glob(S + '/codex_review/symbol_map/out_d1bddab846/map_part*.tsv.gz')):
    for r in csv.DictReader(gzip.open(f, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if r['address'] in want: MAP[r['address']] = r
DINK = re.compile(r'_List_val|_Buynode|_Tree_val|_Vector_val|_Tree_nod|_List_nod|_Freenode|_Tidy@|_Ufill|_Ucopy|_Lmap|_Myhead')
def mhash(a, n):
    try: m, _, off = mb.mask(R, int(a, 16), n)
    except Exception: return None
    return hashlib.sha1(m).hexdigest() if off == n else None
bysize = collections.defaultdict(list)
for a, n in CAT.items(): bysize[n].append(a)
own = set()
for f in glob.glob(S + '/p7_inflight/*.txt'):
    if os.path.basename(f) != 'GEN1.txt': own |= set(re.findall(r'\b([0-9a-f]{8})\b', open(f).read().lower()))
own |= set(re.findall(r'\b([0-9a-f]{8})\b', open(S + '/hp_samples/active.txt').read().lower()))
B = W + '/rebuild/candidates/manual/naming/link_first/agents/B'
# B_LIST dropped (owner 7175c6b3d3: B band open while B is paused)
for f in glob.glob(B + '/state/inflight/*'): own |= set(re.findall(r'\b([0-9a-f]{8})\b', open(f).read().lower()))
own |= {l.split('\t')[0] for l in open(S + '/gen3/AGENT_ROWS.tsv').read().splitlines()[1:]}
OPEN = ('standin', 'split_unknown', 'split_fixable', 'agree_unverified', 'catalog_standin')
os.makedirs(sys.argv[1], exist_ok=True)
with open(os.path.join(sys.argv[1], 'MAPCHECK.tsv'), 'w') as o:
    o.write('address\tverdict\treasons\tmap_tier\tmap_name\thead_status\thead_self\tpdb_sets\n')
    for r in rows:
        a = r['address']; m = MAP.get(a, {}); v = trk.get(a) or {}; why = []
        tier = m.get('tier', '-')
        if not re.match(r'P[123]$', tier): why.append('map tier now %s' % tier)
        if m.get('name') and m['name'] != r['map_name']: why.append('map name changed')
        if DINK.search(r['map_name']): why.append('Dinkumware spelling')
        if re.match(r'\?\?_[GE]', r['map_name']): why.append('deleting destructor (??_G / ??_E rows stay held)')
        n = CAT.get(a); h = mhash(a, n) if n else None
        tw = [b for b in bysize.get(n, []) if b != a and h and mhash(b, n) == h] if h else []
        if tw: why.append('twin ' + ','.join(tw[:3]))
        if a in own: why.append('owned')
        if v.get('status') not in OPEN: why.append('status now %s' % v.get('status'))
        if v.get('self_leaf') != r['current_self']: why.append('HEAD self changed')
        if v.get('self_leaf') == r['map_name']: why.append('already self')
        o.write('\t'.join([a, 'OK' if not why else 'NO', '; '.join(why), tier, r['map_name'], v.get('status') or '-', v.get('self_leaf') or '-', r['in_pdb_set']]) + '\n')
print('rows', len(rows))
