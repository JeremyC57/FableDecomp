#!/usr/bin/env python3
"""candidates4.py: GEN4 copy of GEN1 candidates.py. Changes (main / owner 2026-12-21): B_LIST and hp_samples/active.txt are not
exclusions (B's band is open while B is paused); B's real claims come from $S/gen4/B_CLAIMS.txt (b_claims.py); the B band is not excluded;
vendor rows go to CANDIDATES_VENDOR.tsv (SDK check before any name) instead of EXCLUDED; a PDB object-order neighbour no longer excludes
(weak hint, kept as flag weak_hint:pdb_order for the note). env IDXDIR / EVID / OUTSFX pick the map run (both runs are intersected later).
GEN1 text: step 2. Tier B candidate list (R9 + same-form R8b / R8c) from EVIDENCE_ALL.tsv, minus every ownership / hold /
evidence exclusion. env S, W (worktree), GEN (default $S/gen1). Writes $GEN/CANDIDATES.tsv, $GEN/EXCLUDED.tsv, prints counts."""
import os, re, csv, glob, pickle, collections
S = os.environ['S']; W = os.environ.get('W', S + '/wt_gen1'); G = os.environ.get('GEN', S + '/gen1')
I = pickle.load(open(os.environ.get('IDXDIR', G + '/idx') + '/idx.pkl', 'rb')); trk = I['trk']; pairs = I['pairs']; landed = I['landed']
R = list(csv.DictReader(open(G + '/' + os.environ.get('EVID', 'EVIDENCE_ALL.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE))
HX = re.compile(r'\b(?:0x)?([0-9a-fA-F]{8})\b')
def addrs_of(path):
    s = set()
    for l in open(path, errors='replace'):
        if l.startswith('#'): continue
        for m in HX.finditer(l): s.add(m.group(1).lower())
    return s
LF = W + '/rebuild/candidates/manual/naming/link_first'
own = {}
own['B_claims'] = addrs_of(S + '/gen4/B_CLAIMS.txt')
own['AGENT_ROWS'] = {l.split('\t')[0] for l in open(S + '/gen4/AGENT_ROWS.tsv').read().splitlines()[1:] if l.strip()}
own['HELD_CONFLICT'] = {l.split('\t')[0] for l in open(S + '/gen4/HELD_CONFLICT.tsv').read().splitlines()[1:] if l.strip()}
for f in sorted(glob.glob(S + '/p7_inflight/*.txt')):
    if os.path.basename(f) == 'GEN1.txt': continue
    own['inflight:' + os.path.basename(f)] = addrs_of(f)
for st in ('LF18', 'LF19'):
    own['state:' + st] = addrs_of('%s/agents/state/%s/STATE_%s.md' % (LF, st, st))   # every address the STATE names (superset of its held pairs)
def proven_name(t):
    r = trk.get(t, {})
    if r.get('status') not in ('agree_std', 'agree_pdb'): return ''
    return r.get('pdb_spelling') or landed.get(t, {}).get('self') or r.get('self_leaf') or ''
def tpl_callee(a):
    """a callee (census pair target) whose OWN proven spelling (tracker pdb_spelling, else its landed self) is a template / std name"""
    out = set()
    for s, t in pairs.get(a, []):
        if t == a: continue
        n = proven_name(t)
        if n.startswith('?') and ('?$' in n or '@std@@' in n): out.add((n, t))
    return sorted(out)
def any_proven_callee(a):
    return any(t != a and proven_name(t).startswith('?') for s, t in pairs.get(a, []))
import sys; sys.path.insert(0, S + '/gen1/tools'); from shapes import demangle_parts
REALCLS = set(I['hdrs'])
for k_ in ('egor', 'fablewin', 'egod'):
    for s_ in I['pdb'][k_]:
        for m_ in re.finditer(r'@([A-Z]\w+)@@', s_): REALCLS.add(m_.group(1))
for l_ in open(W + '/ghidra_out/struct_layouts_egor.tsv', errors='replace'):
    if l_.startswith('@STRUCT\t'): REALCLS.add(l_.split('\t')[1])
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
ent = CP.catalog(W)
# address spans of vendor code (catalog modules and neighbours, 2026-12-21 survey); the B band 0x00900000-0x00BFFFFF is excluded anyway
VENDOR = [(0x00BFE000, 0x00C08000, 'MSVCR71 CRT / LZO 1.08 (_global C run-time block)'),
          (0x00C08000, 0x00C88000, 'GameCODA audio SDK / libpk (PK*, CSal*, CCoda*, CEAX*)'),
          (0x00C88000, 0x00CA4000, 'libvorbis / libogg (COggVorbisStream block)'),
          (0x00CA4000, 0x00CB2000, 'DirectShow strmbase (CBaseRenderer, CBasePin, CPosPassThru)')]
MAIN_HOLD = [r'^@ilog2?@4$', r'^\?erase@CRetailVector_pod8@@', r'^\?\?1CRetailTree_erase[0-9a-f]{8}@@QAE@XZ$']
# the identifier of the current spelling, looked up in the three PDB name sets: if a decorated name with that identifier (same scope) exists
# and no landed address is proven under it, the spelling may be the real name of this address: excluded (main: "if you can't rule it out")
pdball = I['pdb']['egor'] | I['pdb']['fablewin'] | I['pdb']['egod']
proven_at = collections.defaultdict(list)
for t_, r_ in trk.items():
    if r_.get('status') == 'agree_pdb' and r_.get('pdb_spelling'): proven_at[r_['pdb_spelling']].append(t_)
_rn = {}
byid = collections.defaultdict(set)
for n_ in pdball:
    m_ = re.match(r'\?([A-Za-z_]\w*)@([A-Za-z_]\w*@)*@', n_) or re.match(r'[_@]([A-Za-z_]\w*?)(?:@\d+)?$', n_)
    if m_: byid[m_.group(1)].add(n_)
def realname(sym):
    """free / C spellings only (member names of the stand-in classes T / S / ... are shape labels): every PDB name whose identifier is the
    spelling's identifier, or whose ?Method@Class@@ is its Class_Method split; one that no address is proven under means this address may
    be that function: excluded (main 2026-12-21)."""
    if sym in _rn: return _rn[sym]
    k_, id_, cls_ = demangle_parts(sym); hit = ''
    if id_ and not cls_ and (k_.startswith('c_') or k_.startswith('free')):
        cands_ = set(byid.get(id_, ()))
        parts = id_.split('_')
        for i_ in range(1, len(parts)):
            c_, m_ = '_'.join(parts[:i_]), '_'.join(parts[i_:]).strip('_')
            if m_: cands_ |= {n for n in byid.get(m_, ()) if ('@' + c_ + '@') in n}
        free = sorted(n for n in cands_ if not proven_at.get(n))
        if free: hit = free[0][:70] + ('(+%d)' % (len(free) - 1) if len(free) > 1 else '')
    _rn[sym] = hit; return hit
cands, excl = [], []; cnt = collections.Counter()
for r in R:
    a = r['address']; rec = r['recipe']
    if rec == 'R9_UNIQUE_STANDIN': lane = 'R9'
    elif rec in ('R8b_BINDER_STANDIN', 'R8c_BINDER_MODEL') and r['fix_kind'].startswith('respell only'): lane = rec[:3]
    else: continue
    cnt['start:' + lane] += 1
    why = [k for k, s in own.items() if a in s]
    for vs in filter(None, r['vft_slots'].split(';')):
        c_ = vs.split('@')[0].split('::')[-1]
        if c_ in I['hdrs']: why.append('evidence:rtti_class_header:' + c_); break
    mp = r['map'].split('|')
    if len(mp) > 1 and mp[1] != 'OPEN': why.append('evidence:map_' + mp[1])
    weak = ('weak_hint:pdb_order ' + r['pdb_order'][:120]) if r['pdb_order'] else ''
    if r['trk_pdb']: why.append('evidence:trk_pdb')
    if r['trk_rtti']: why.append('evidence:trk_rtti')
    if 'map candidate' in r['notes']: why.append('evidence:map_candidate')
    if r['proposed_pdb_sets']: why.append('evidence:pdb_set')
    if lane == 'R9':
        tc = tpl_callee(a)
        if tc: why.append('callee_evidence:' + tc[0][0][:60])
        elif any_proven_callee(a): cnt['info:R9 calls some proven C++ callee (kept)'] += 1
    if a in I['stale']: why.append('stale_census_row')
    k_, id_, cls_ = demangle_parts(r['self'])
    if cls_ and cls_ in REALCLS: why.append('evidence:class_token_is_pdb_or_header_class:' + cls_)
    if k_ in ('other', 'none'): why.append('shape:' + k_)
    if '?$' in r['self']: why.append('shape:template_self')
    if r['grade'] not in ('MATCH', 'RELOCATION_MATCH'): why.append('grade:' + r['grade'])
    # main 2026-12-21: vendor code (real names come from the vendor's source), main's holds, real-looking current spellings
    v_ = int(a, 16); lib = ''
    for lo_, hi_, nm_ in VENDOR:
        if lo_ <= v_ < hi_: lib = nm_
    mod_ = ent.get(a, {}).get('Module', '')
    if re.search(r'vorbis|ogg|lzo|strmbase|Coda|^PK|^CSal|^CEAX|msvcr|crt', mod_, re.I): lib = lib or ('module:' + mod_)
    if any(re.match(h_, r['self']) for h_ in MAIN_HOLD): why.append('main_hold')
    rn_ = realname(r['self'])
    if rn_: why.append('real_name_possible:' + rn_)
    r['vendor'] = lib; r['weak_hint'] = weak
    if why:
        excl.append((a, lane, r['self'], ';'.join(why)))
        for w in set(x.split(':')[0] + (':' + x.split(':')[1] if x.startswith(('inflight', 'state', 'evidence:map', 'shape', 'grade', 'vendor')) else '') for x in why): cnt['excl:' + w] += 1
        cnt['excluded:' + lane] += 1
    else:
        cands.append(r); cnt['kept:' + lane] += 1
SFX = os.environ.get('OUTSFX', '')
vend = [r for r in cands if r['vendor']]; cands = [r for r in cands if not r['vendor']]
cnt['vendor (to CANDIDATES_VENDOR)'] = len(vend)
for fn_, rows_ in (('CANDIDATES', cands), ('CANDIDATES_VENDOR', vend)):
  with open(G + '/%s%s.tsv' % (fn_, SFX), 'w') as f:
    keys = ['address', 'lane', 'self', 'grade', 'size', 'refs', 'vft_slots', 'tables_no_rtti', 'table_class_by_store', 'n_exact_binders', 'binder_spellings',
            'proposed', 'src_form', 'twins', 'neighbours', 'vendor', 'weak_hint']
    f.write('\t'.join(keys) + '\n')
    for r in rows_:
        r = dict(r); r['lane'] = 'R9' if r['recipe'] == 'R9_UNIQUE_STANDIN' else r['recipe'][:3]
        f.write('\t'.join(str(r[k]) for k in keys) + '\n')
with open(G + '/EXCLUDED%s.tsv' % SFX, 'w') as f:
    f.write('address\tlane\tself\treasons\n')
    for x in excl: f.write('\t'.join(x) + '\n')
for k in sorted(cnt): print(cnt[k], k, sep='\t')
