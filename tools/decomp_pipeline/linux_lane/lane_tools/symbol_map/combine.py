#!/usr/bin/env python3
"""combine.py OUT: one row per retail address from every source, with a confidence tier and the conflicts.

Run after match_bytes.py: python3 -I combine.py OUT  (env REPO, optional CODEX_MAP = Codex retail_map dir, CODEX_PROBE = its probe.tsv)
Writes OUT/map_partNN.tsv.gz (address-sorted), OUT/DISAGREE_NAMES.tsv, OUT/NEW_FOR_OPEN.tsv, OUT/map_summary.json.
Sources (placement evidence, each independent of the tracker's own spelling unless noted):
  trk   naming/status/NAMES.tsv (symbol, status, basis)           -- the project's agreed name
  byt   match_bytes.py B1 / B2 (exact masked bytes) and match_fuzzy.py F1 (unique instruction shape)
  ref   match_prop.py votes measured >= 99 % (strong position votes or shape-confirmed); ref2 about 97 %; ref1 about 85 %; refx contested
  cdx   Codex retail_map automatic (vtable slots / literals / registrations in two donors); cdxr = its probable / review tier
  lib   rebuild/oracles/library_signatures.tsv + vendor_signatures.tsv, confidence high
  rtti  ghidra_out/labels_rtti_port*.tsv
  prop  Codex round-18 proposals (probe.tsv), unverified
Tiers
  P3 three placement sources agree on one name     P2 two agree     P1 one source only (tracker agree_pdb counts as one)
  LIB library signature (high)                     STD tracker agree_std / agree_proc
  DESC tracker agree_descriptive, no proven source  CAND only a reference-only / review / proposal source
  CONFLICT placement sources disagree (listed)      OPEN tracked but no name from any source     (untracked, unnamed addresses are not listed)
"""
import sys, os, csv, gzip, json, collections, glob
csv.field_size_limit(10 ** 9)
OUT = sys.argv[1]; REPO = os.environ['REPO']
sys.path.insert(0, REPO + '/tools/decomp_pipeline')
import naming_status as ns
norm = ns.norm


def tsv(p, **kw):
    op = gzip.open if p.endswith('.gz') else open
    return csv.DictReader(op(p, 'rt', encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE, **kw)


src = collections.defaultdict(dict)      # addr -> source -> set(names)
def add(a, s, n):
    if n: src[a.lower()].setdefault(s, set()).add(norm(n))
def addnames(a, s, names):          # decorated names first; a PDB static (L:/G: record, undecorated) only when no public names the address
    ns = [n for n in names.split(' ') if n and not n.startswith('proc:')]; dec = [n for n in ns if n[1:2] != ':']
    for n in dec or ['static ' + n[2:] for n in ns[:1]]: add(a, s, n)
import zlib
HOLD = int(os.environ.get('HOLDOUT', '0'))
def held(a): return bool(HOLD) and len(a) == 8 and zlib.crc32(a.encode()) % 100 < HOLD

trk = {r['address']: r for r in tsv(REPO + '/rebuild/candidates/manual/naming/status/NAMES.tsv')}
intext = {}
for r in tsv(OUT + '/bytes_pairs.tsv.gz'):          # exact masked bytes (B1 unique, B2 reference-confirmed)
    intext[r['retail']] = r['in_text']
    if r['tier'] in ('B1', 'B2'):
        for n in r['names'].split(' '):
            if n and not n.startswith('proc:'): add(r['retail'], 'byt', n)
for r in tsv(OUT + '/fuzzy_pairs.tsv.gz'):          # instruction shape unique on both sides
    if r['tier'] == 'F1':
        for n in r['names'].split(' '):
            if n and not n.startswith('proc:'): add(r['retail'], 'byt', n)
for r in (x for f in sorted(glob.glob(OUT + '/prop_pairs_*.tsv.gz')) for x in tsv(f)):           # anchored reference propagation (PRECISION.tsv)
    intext[r['retail']] = r['in_text']; c = r['class']
    if '!' in c: s = 'refx'
    elif c[-1] == 's' or c.endswith('s~') or r['shape'] in ('S1', 'S2'): s = 'ref'          # measured >= 99 %
    elif c.startswith(('v2', 'v3')): s = 'ref2'                                             # measured about 97 %
    else: s = 'ref1'                                                                        # measured about 85 % (code), 95 % (data)
    addnames(r['retail'], s, r['names'])
VT = {'rt7', 'rt4', 'rt0', 'rt3', 'rt2', 'vs2', 'vsE', 'vsW'}          # match_vt.py: measured 100 % against the tracker
for r in (x for f in sorted(glob.glob(OUT + '/vt_pairs_*.tsv.gz')) for x in tsv(f)):
    addnames(r['retail'], 'vt' if r['rule'] in VT else 'refx', r['names'])
for r in (x for f in sorted(glob.glob(OUT + '/fw_pairs_*.tsv.gz')) for x in tsv(f)):   # match_fw.py: +e (both donors agree) 98.7 %; alone 94 %
    c = r['rule']; addnames(r['retail'], 'refx' if 'x' in c or c.endswith('-e') else 'fwe' if c.endswith('+e') else 'fw', r['names'])
for r in (x for f in sorted(glob.glob(OUT + '/cf_pairs_*.tsv.gz')) for x in tsv(f)):   # confirm.py: the candidate's own references match the donor's (99.6 % on the holdout)
    if r['rule'] != 'cf0': addnames(r['retail'], 'cf', r['names'])
libstat = collections.defaultdict(collections.Counter); liblib = {}; libtrk = collections.defaultdict(lambda: [0, 0])
for f in ('library_signatures.tsv', 'vendor_signatures.tsv'):
    for r in tsv(REPO + '/rebuild/oracles/' + f):
        if not r.get('symbol') or r['address'].startswith('#'): continue
        ok = r.get('reloc_bad', '') in ('', '0'); L = r['lib']; libstat[L]['matched'] += 1
        liblib[r['address'].lower()] = L
        if r['confidence'] == 'high' and ok: add(r['address'], 'lib', r['symbol']); libstat[L]['proven'] += 1      # lib_verify-grade: whole section, relocations resolved, unique or pinned
        elif r['confidence'] == 'medium' and ok and r.get('retail_copies', '1') in ('', '1'): add(r['address'], 'libm', r['symbol']); libstat[L]['very_likely_candidates'] += 1
        else: add(r['address'], 'libx', r['symbol']); libstat[L]['ambiguous'] += 1
for f in glob.glob(REPO + '/ghidra_out/labels_rtti_port*.tsv'):
    for l in open(f, encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 2 and len(p[0]) == 8: add(p[0], 'rtti', p[1])
CM = os.environ.get('CODEX_MAP')
if CM:
    for r in tsv(CM + '/results/retail_symbols.tsv'): add(r['address'], 'cdx', r['decorated'])
    for r in tsv(CM + '/results/needs_review.tsv.gz'): add(r['address'], 'cdxr', r['symbol'])
if os.environ.get('CODEX_PROBE'):
    for r in tsv(os.environ['CODEX_PROBE']): add(r['address'], 'prop', r['new_symbol'])

# Evidence families: sources of one kind count once. vt / cdx / rtti are all "vftable slot or RTTI position in a donor".
FAM = {'vt': 'slot', 'cdx': 'slot', 'rtti': 'slot'}; SEMI = {'byt', 'fwe'}      # SEMI: a second family when it agrees, a candidate alone (92 % / too few cases)
def fams(keys): return {FAM.get(k, k) for k in keys}
STRONG = ('byt', 'ref', 'vt', 'cf', 'fwe', 'cdx', 'lib', 'rtti'); WEAK = ('libm', 'ref2', 'fw', 'ref1', 'cdxr', 'prop', 'libx', 'refx')
score = collections.defaultdict(lambda: [0, 0]); bykind = collections.Counter(); bysrc = collections.Counter(); libchk = collections.defaultdict(lambda: [0, 0])
ranked = []; PROVEN = {'agree_pdb'}; rows = []; dis = []; new = []; tiers = collections.Counter(); bystat = collections.Counter()
for a in sorted(set(trk) | set(src)):
    t = trk.get(a); s = src.get(a, {})
    tsym = norm(t['symbol']) if t and t['symbol'] else ''; st = t['status'] if t else 'untracked'
    votes = collections.Counter()
    for k in STRONG:
        for n in s.get(k, ()): votes[n] += 1
    multi_alias = any(len(s.get(k, ())) > 1 for k in STRONG)      # a donor fold: several names at one donor address
    hd = st == 'agree_pdb' and held(a)
    tname_ok = st in ('agree_pdb', 'agree_std', 'agree_proc', 'agree_descriptive') and not hd
    if tname_ok and st == 'agree_pdb': votes[tsym] += 1
    stp = st == 'agree_pdb' and not hd
    strong_names = {n for k in STRONG for n in s.get(k, ())}
    conflict = ''
    if strong_names:
        best, nb = votes.most_common(1)[0]
        # conflict: two strong sources with disjoint name sets, or a settled tracker name outside every strong set
        sets = [s[k] for k in STRONG if k in s]
        disjoint = any(not (x & y) for i, x in enumerate(sets) for y in sets[i + 1:])
        if tname_ok and tsym and tsym not in strong_names: disjoint = True
        if disjoint:
            tier = 'CONFLICT'; conflict = ' | '.join(k + '=' + ','.join(sorted(s[k])) for k in STRONG if k in s)
            name = tsym if tname_ok else best
        else:
            common = set.intersection(*sets) if sets else set()
            name = tsym if (tname_ok and tsym in strong_names) else (sorted(common)[0] if common else best)
            agreeing = [k for k in STRONG if k in s and name in s[k]]; n_src = len(fams(agreeing)) + (1 if stp else 0)
            tier = 'LIB' if set(s) & {'lib'} and n_src == 1 else 'P3' if n_src >= 3 else 'P2' if n_src == 2 else 'P1'
            if n_src == 1 and not stp and set(agreeing) <= SEMI: tier = 'CAND'      # exact-bytes / unique-shape alone measured 92 % on the holdout: a lead only
            if len(common) > 1 and not (tname_ok and tsym in common): tier += 'a'      # alias set: the donor folds several names here
    elif tname_ok:
        name = tsym; tier = {'agree_pdb': 'P1', 'agree_std': 'STD', 'agree_proc': 'STD', 'agree_descriptive': 'DESC'}[st]
    elif any(k in s for k in WEAK):
        k = next(k for k in WEAK if k in s); name = sorted(s[k])[0]; tier = 'CAND'
    elif t:
        name = ''; tier = 'OPEN'
    else: continue
    kind = 'code' if (intext.get(a) == '1' or (len(a) == 8 and 0x401000 <= int(a, 16) < 0x122c8a8)) else 'data'
    srcs = ','.join(k for k in STRONG + WEAK if k in s) + (',trk' if tname_ok else '')
    if hd and tier != 'OPEN':          # holdout: was the withheld tracker name recovered?
        cls_ = tier if tier != 'CAND' else 'CAND:' + next((k for k in WEAK if k in s), 'byt')
        if tier in ('P1', 'P1a'): cls_ += ':' + '+'.join(k for k in STRONG if k in s)
        score[cls_][0 if (tsym == name or (tier.endswith('a') and tsym in strong_names)) else 1] += 1
    bykind[(tier.rstrip('a') if tier[0] == 'P' else tier, kind)] += 1
    for k in s: bysrc[(k, kind, 'named' if tier not in ('OPEN', 'CAND', 'CONFLICT') else tier)] += 1
    for k in ('lib', 'libm', 'libx'):
        if k in s and st in ('agree_pdb', 'agree_std', 'agree_proc'):
            libchk[k][0 if tsym in s[k] else 1] += 1; libtrk[liblib.get(a, '?')][0 if tsym in s[k] else 1] += 1
    if 'libm' in s:          # "very likely" = unique medium match that a second source or the tracker's own name agrees with
        second = (tsym and tsym in s['libm']) or any(s[k2] & s['libm'] for k2 in s if k2 not in ('libm', 'libx'))
        libstat[liblib.get(a, '?')]['very_likely' if second else 'medium_unconfirmed'] += 1
    rows.append((a, name, kind, tier, srcs.strip(','), st, tsym if tsym != name else '', conflict))
    tiers[tier] += 1; bystat[(st, tier)] += 1
    if tier == 'CONFLICT':
        dis.append((a, st, tsym, conflict))
        oth = collections.Counter(n for k in STRONG for n in s.get(k, ()) if n != tsym); on = oth.most_common(1)[0][0] if oth else ''
        oc = len(fams(k for k in STRONG if on in s.get(k, ()) and k not in SEMI))
        def strip_w(x): return x.replace('_W', 'G')
        cls_ = ('9 wchar_t spelling only (G v _W)' if on and strip_w(on) == strip_w(tsym) else
                '1 best-guess name, 2+ evidence families give one PDB name' if st == 'agree_descriptive' and oc >= 2 else
                '2 best-guess name, 1 proven-tier source gives a PDB name' if st == 'agree_descriptive' else
                '3 settled PDB name, 2+ evidence families give another' if st == 'agree_pdb' and oc >= 2 else
                '4 settled PDB name, 1 source gives another (often a retail fold / alias)' if st == 'agree_pdb' else
                '5 std / compiler name v a source' if tname_ok else '6 sources disagree with each other (no settled name)')
        ranked.append((cls_, a, st, tsym, str(oc), on, conflict))
    elif t and not tname_ok and name and tier not in ('OPEN',) and name != tsym:
        new.append((a, st, tier, srcs.strip(','), tsym, name))

per = 9000
for i in range(0, len(rows), per):
    with gzip.open(OUT + '/map_part%02d.tsv.gz' % (i // per), 'wt') as f:
        f.write('address\tname\tkind\ttier\tsources\ttracker_status\ttracker_symbol_if_other\tconflict\n')
        for r in rows[i:i + per]: f.write('\t'.join(r) + '\n')
def split_write(base, head, items, per=2500):
    for i in range(0, max(len(items), 1), per):
        with open(OUT + '/%s_%02d.tsv' % (base, i // per), 'w') as f:
            f.write(head + '\n')
            for r in items[i:i + per]: f.write('\t'.join(r) + '\n')
split_write('DISAGREE_RANKED', 'class\taddress\ttracker_status\ttracker_symbol\tsources_for_other\tother_name\tevidence', sorted(ranked), 1000)
split_write('DISAGREE_NAMES', 'address\ttracker_status\ttracker_symbol\tsources', dis, 1200)
split_write('NEW_FOR_OPEN', 'address\ttracker_status\ttier\tsources\ttracker_symbol\tmap_name', new, 1500)
with open(OUT + '/COVERAGE.tsv', 'w') as f:
    f.write('tier\tcode\tdata\n')
    for t_ in ('P3', 'P2', 'P1', 'LIB', 'STD', 'DESC', 'CAND', 'CONFLICT', 'OPEN'): f.write('%s\t%d\t%d\n' % (t_, bykind[(t_, 'code')], bykind[(t_, 'data')]))
    f.write('\nsource\tkind\taddresses_named_tier\tcandidate\tconflict\topen\n')
    for k in STRONG + WEAK:
        for kd in ('code', 'data'): f.write('%s\t%s\t%d\t%d\t%d\t%d\n' % (k, kd, bysrc[(k, kd, 'named')], bysrc[(k, kd, 'CAND')], bysrc[(k, kd, 'CONFLICT')], bysrc[(k, kd, 'OPEN')]))
with open(OUT + '/LIBRARY_COVERAGE.tsv', 'w') as f:
    f.write('library\tmatched\tproven\tvery_likely(second source agrees)\tmedium_unconfirmed\tambiguous\ttracker_agree\ttracker_disagree\n')
    for L in sorted(libstat): c = libstat[L]; f.write('%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n' % (L, c['matched'], c['proven'], c['very_likely'], c['medium_unconfirmed'], c['ambiguous'], *libtrk[L]))
    f.write('\ncheck against tracker settled names\tagree\tdisagree\n')
    for k in ('lib', 'libm', 'libx'): f.write('%s\t%d\t%d\n' % (k, *libchk[k]))
if HOLD:
    with open(OUT + '/HOLDOUT_TIERS.tsv', 'w') as f:
        f.write('final_tier_of_withheld_address\trecovered\twrong\tprecision\n')
        for k, (y, n) in sorted(score.items()): f.write('%s\t%d\t%d\t%.4f\n' % (k, y, n, y / (y + n)))
    print(open(OUT + '/HOLDOUT_TIERS.tsv').read())
json.dump({'rows': len(rows), 'tiers': dict(tiers), 'by_tracker_status': {'%s/%s' % k: v for k, v in sorted(bystat.items())},
           'conflicts': len(dis), 'new_names_for_open_records': len(new)}, open(OUT + '/map_summary.json', 'w'), indent=1)
print(json.dumps(dict(tiers)), 'conflicts', len(dis), 'new', len(new)); print(collections.Counter(r[0] for r in ranked))
