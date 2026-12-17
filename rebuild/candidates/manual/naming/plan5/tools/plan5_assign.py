#!/usr/bin/env python3
"""plan5_assign.py: write PLAN5's lane assignment from one census (2026-12-17).

Inputs (all regenerated from a census by repo tools; see PLAN5.md section 0):
  $S/census/out/trk/real.json          naming_status records (census tracker)
  $S/plan5w/plan3/out/ADDR_FAMILY.tsv  plan3 family/group per address
  $S/plan5w/plan3/idx/rows.tsv         row -> source, headers
  $S/plan5w/inv/ADDR_INVENTORY.tsv     inventory.py (open + agree_unverified + agree_descriptive)
  rebuild/candidates/manual/pending/2026-12-15_naming_census/{NAMING_WORK,TRACKER_DIFF,NEVER_RECORDED}.tsv
  rebuild/oracles/{self_symbols,descriptive_names}.tsv, rebuild/include/engine/*.h

Rules:
  1. Lane by family (LANE below).
  2. Owner units are never split. A record belongs to a specific group (ADDR_FAMILY `group`,
     catch-alls excluded) and / or to an engine class (a class with a
     rebuild/include/engine/<Class>.h). Groups and classes that share a record are joined
     (union-find), and the whole component goes to the lane that holds most of it
     (ties: a Claude lane before Codex). Parked records stay parked. The summary's
     split_groups / split_classes / split_components must all be 0.
     (2026-12-17 review: the earlier two-pass loop let the class pass undo the group pass and
     left 26 groups split while reporting 0.)
  3. Naming checks outside the open set go to lane TRUTH (coordinator, table-only kits):
     F2*, X1..X9. NOT_APPLIED_DISPOSITION.tsv says where each pass 33 refused unit is now.

Usage: python3 plan5_assign.py S_DIR PLAN5_DIR
"""
import collections, csv, glob, json, os, re, sys

csv.field_size_limit(10 ** 9)
S, P = sys.argv[1:3]
CENSUS = 'rebuild/candidates/manual/pending/2026-12-15_naming_census/'

LANE = {}
for f in 'C8 D8 C9 D9 C2 D2 D13 D12 C11 C10 D11 C4'.split(): LANE[f] = 'CODEX'
for f in 'A1 A2 E1 E2 E3 C7 F1 B2 B6a'.split(): LANE[f] = 'A'
for f in 'C5 C6 D7 B8 D5 D5b'.split(): LANE[f] = 'B'
for f in 'B7 C3 D3 C1 D1 D10 B1 B3 B4 B5 B6b B6c B6d B9'.split(): LANE[f] = 'C'
for f in 'D4 D6 R0 U0'.split(): LANE[f] = 'PARKED'
for f in 'F2 G1'.split(): LANE[f] = 'TRUTH'
ACTIVE = ['A', 'B', 'C', 'CODEX']            # tie order: Claude lanes first
OPEN = {'split_fixable', 'split_unknown', 'split_pdb_multi', 'rtti_conflict',
        'rtti_identified', 'standin', 'unmeasured'}
CATCHALL = {'', '(global)', 'vector<>', 'CCountedPointer<>', '_Rb_tree<>', '<t>', '_$E1'}
HEADERS = {f[:-2] for f in os.listdir('rebuild/include/engine') if f.endswith('.h')}


def tsv(p):
    return list(csv.DictReader(open(p), delimiter='\t'))


rec = json.load(open(S + '/census/out/trk/real.json'))
af = {r['address']: r for r in tsv(S + '/plan5w/plan3/out/ADDR_FAMILY.tsv')}
inv = tsv(S + '/plan5w/inv/ADDR_INVENTORY.tsv')
rows_idx = {}
for l in open(S + '/plan5w/plan3/idx/rows.tsv'):
    x = l.rstrip('\n').split('\t')
    rows_idx[x[0]] = (x[1], {h for h in (x[2].split(',') if len(x) > 2 and x[2] else []) if h})
selfsym = {r['address']: r['symbol'] for r in tsv('rebuild/oracles/self_symbols.tsv') if r['symbol']}
dnames = {r['address']: r for r in tsv('rebuild/oracles/descriptive_names.tsv')}
nw = tsv(CENSUS + 'NAMING_WORK.tsv')
nwclass = collections.defaultdict(set)
for r in nw: nwclass[r['address']].add(r['class'])


def owner_class(sym):
    m = re.match(r'\?{1,2}[^?@$][^@]*@([A-Za-z_]\w*)@@', sym or '')
    if m and m.group(1) in HEADERS: return m.group(1)
    m = re.match(r'\?([A-Za-z_][A-Za-z0-9]*)_\w+@@Y', sym or '')        # Class_Method stand-ins
    if m and m.group(1) in HEADERS: return m.group(1)
    return ''


def physical_rows(census_rows, r):
    """Census rows_touched plus every row the tracker record itself names: the self row (`source`, when a spelling is
    marked `(self)`) and each `(<row>)` in `spellings`. Codex review 18 found 35 records whose census footprint missed one."""
    rows = [x for x in census_rows.split(',') if x]
    sp = r.get('spellings', '')
    extra = re.findall(r'\(([0-9a-f]{8})\)', sp)
    src = r.get('source', '')
    m = re.search(r'_([0-9a-f]{8})\.cpp$', src)
    if m and '(self)' in sp: extra.append(m.group(1))
    for x in extra:
        if x not in rows: rows.append(x)
    return ','.join(rows)


HDR = ['address', 'tracker_status', 'family', 'group', 'kind', 'side', 'region', 'catalog_name',
       'self_symbol', 'spellings', 'source', 'rows_touched', 'target_or_best', 't3', 'unit', 'note']
items = {}    # address -> dict
for x in inv:
    a, st, fam = x['address'], x['tracker_status'], x['family']
    f = fam.split('_')[0]
    if st in OPEN: ln = LANE.get(f, 'PARKED')
    elif st == 'agree_unverified': ln = LANE.get(f, 'TRUTH') if f != 'F2' else 'TRUTH'
    else: continue            # agree_descriptive: only the rechecks below
    note = x.get('note', '')
    q = af.get(a) or af.get(note.split('=')[-1] if 'funclet_record_of' in note else '', {})
    r = rec.get(a, {})
    tb = q.get('target_or_best', '')
    cls = owner_class(tb) or owner_class(selfsym.get(a, '')) or owner_class(r.get('self_leaf', ''))
    items[a] = dict(address=a, tracker_status=st, family=fam, group=q.get('group', ''), kind=q.get('kind', ''),
                    side=q.get('side', ''), region=q.get('region', ''), catalog_name=r.get('catalog', ''),
                    self_symbol=r.get('self_leaf', ''), spellings=r.get('spellings', '')[:300],
                    source=r.get('source', ''), rows_touched=physical_rows(q.get('rows_touched', ''), r), target_or_best=tb,
                    t3=x.get('t3', ''), unit='', note=note, lane=ln, cls=cls)

# F2 buckets (agree_unverified with no PDB hint)
one_pdb = {r['address'] for r in tsv('rebuild/candidates/manual/naming/status/ONE_PDB.tsv')}
for it in items.values():
    if it['family'].startswith('F2'):
        sp = it['self_symbol'] or it['spellings'].split(' (')[0]
        if it['address'] in one_pdb: b = 'F2a_one_pdb'
        elif re.match(r'^_{1,2}[A-Za-z]', sp) and not sp.startswith('?'): b = 'F2b_toolchain_c_name'
        elif it['address'] in dnames: b = 'F2c_has_basis_line'
        else: b = 'F2d_needs_basis'
        it['family'] = b

# Regroup: owner units never split (components of group and engine class)
moves = collections.Counter()
par = {}
def find(x):
    while par.setdefault(x, x) != x:
        par[x] = par[par[x]]; x = par[x]
    return x
def keys(it):
    ks = []
    if it['group'] not in CATCHALL: ks.append('g:' + it['group'])
    if it['cls']: ks.append('c:' + it['cls'])
    return ks
act = [it for it in items.values() if it['lane'] in ACTIVE]
for it in act:
    ks = keys(it)
    for k in ks[1:]: par[find(k)] = find(ks[0])
comp = collections.defaultdict(list)
for it in act:
    ks = keys(it)
    if ks: comp[find(ks[0])].append(it)
for k, L in sorted(comp.items()):
    c = collections.Counter(it['lane'] for it in L)
    if len(c) < 2: continue
    best = sorted(c, key=lambda ln: (-c[ln], ACTIVE.index(ln)))[0]
    for it in L:
        if it['lane'] != best: moves[(it['lane'], best)] += 1; it['lane'] = best
for it in items.values():
    it['unit'] = ('class:' + it['cls']) if it['cls'] else (('group:' + it['group']) if it['group'] not in CATCHALL else '')
def nsplit(keyf):
    d = collections.defaultdict(set)
    for it in act:
        k = keyf(it)
        if k: d[k].add(it['lane'])
    return sum(1 for v in d.values() if len(v) > 1)
split_groups = nsplit(lambda it: it['group'] if it['group'] not in CATCHALL else '')
split_classes = nsplit(lambda it: it['cls'])
split_components = nsplit(lambda it: find(keys(it)[0]) if keys(it) else '')

# TRUTH extras: checks outside the open set
extra = []
assigned = set(items)
def add_extra(a, fam, note, st=''):
    if a in assigned or a in {e['address'] for e in extra if e['family'] == fam}: return
    r = rec.get(a, {})
    extra.append(dict(address=a, tracker_status=st or r.get('status', '-'), family=fam, group='', kind='check', side='',
                      region='', catalog_name=r.get('catalog', ''), self_symbol=selfsym.get(a, r.get('self_leaf', '')),
                      spellings=r.get('spellings', '')[:300], source=r.get('source', ''), rows_touched='',
                      target_or_best='', t3='', unit='', note=note, lane='TRUTH'))
# X1 agree_descriptive whose spelling is not a plain descriptive one (PDB names take no line; placeholders are not names)
for it in inv:
    if it['tracker_status'] != 'agree_descriptive': continue
    cl = nwclass.get(it['address'], set())
    bad = sorted(c for c in cl if c != 'descriptive')
    if bad: add_extra(it['address'], 'X1_descriptive_recheck', 'spelling class ' + ','.join(bad), 'agree_descriptive')
# X2 stale descriptive lines (line symbol is neither the landed self name nor bound there)
bind = collections.defaultdict(set)
for r in tsv('rebuild/oracles/reloc_bindings.tsv'): bind[r['symbol']].add(r['target'])
for a, r in dnames.items():
    if a in selfsym and selfsym[a] != r['symbol'] and a not in bind.get(r['symbol'], ()):
        add_extra(a, 'X2_stale_descriptive_line', 'line says ' + r['symbol'][:150])
for a, r in dnames.items():      # a line on a record that needs none (PDB / std name) or on no record at all
    st = rec.get(a, {}).get('status', 'no record')
    if st in ('agree_pdb', 'agree_std', 'agree_proc', 'no record'):
        add_extra(a, 'X2_stale_descriptive_line', 'record is %s; line says %s' % (st, r['symbol'][:120]))
# X3 one self name at several addresses (the tracker's self leaf of every landed row, not only self_symbols.tsv;
#    per-TU compiler names and the PDB's own shared names, SHARED_PDB.tsv, are not conflicts)
PER_TU = re.compile(r'^(_\$E\d+|_\$S\d+|\?\$S\d+@|.*\?A0x[0-9a-f]{8}@)')
shared_pdb = {r['symbol'] for r in tsv('rebuild/candidates/manual/naming/status/SHARED_PDB.tsv')}
funclet = {r['address'] for r in tsv(CENSUS + 'LANDED_STATE.tsv') if r['funclet'] != 'n'}    # thin rows carry their parent's Leaf
s2a = collections.defaultdict(set)
for a, r in rec.items():
    s = r.get('self_leaf', '') or selfsym.get(a, '')
    if r.get('landed') == 'y' and s and not PER_TU.match(s) and s not in shared_pdb and a not in funclet: s2a[s].add(a)
x3_all = sum(len(v) for v in s2a.values() if len(v) > 1)
x3_names = sum(1 for v in s2a.values() if len(v) > 1)
for s, v in s2a.items():
    if len(v) > 1:
        for a in v: add_extra(a, 'X3_one_name_many_addresses', '%d addresses share %s' % (len(v), s[:150]))
# X4 tracker and objects disagree
for r in tsv(CENSUS + 'TRACKER_DIFF.tsv'):
    add_extra(r['address'], 'X4_tracker_object_diff', 'tracker %s, objects %s' % (r['tracker_status'], r['object_status']))
# X5 never recorded targets
for r in tsv(CENSUS + 'NEVER_RECORDED.tsv'):
    add_extra(r['target'], 'X5_never_recorded', '%s %s binders %s' % (r['class'], r['symbol'][:120], r['binders'][:60]))
# X6 multi-target bindings
for s, v in bind.items():
    if len(v) > 1:
        for a in v: add_extra(a, 'X6_multi_target_binding', '%d targets for %s' % (len(v), s[:150]))

# X5b never-recorded spellings at addresses no lane holds
for r in nw:
    if r['in_table'] == 'n': add_extra(r['address'], 'X5_never_recorded', 'spelling not in the table: ' + r['spelling'][:150])
# X7 queue lines still open although the address agrees on another spelling (census tracker's QUEUE_STATUS)
for r in tsv(S + '/census/out/trk/real/QUEUE_STATUS.tsv'):
    a = r['address'].lower()
    st = rec.get(a, {}).get('status', 'no record')
    if r['status'] in ('open', 'partial') and st.startswith('agree'):
        add_extra(a, 'X7_queue_line_vs_landed', 'queue %s line %s wants %s' % (r['tag'], r['line'], r['correct_symbol'][:120]), st)
# X8 T3_PORT_QUEUE lines on addresses that are closed or have no record: a = strike candidates (plan4 list), b = the name
#    agrees but the line records debt that is still there (the tracker agrees by name only)
strike = set()
for r in tsv('rebuild/candidates/manual/naming/plan4/T3_STRIKE_CANDIDATES.tsv'):
    strike |= {x.lower() for x in re.findall(r'[0-9a-fA-F]{8}', r['addresses'])}
for r in tsv('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'):
    for a in re.findall(r'[0-9a-fA-F]{8}', r['address']):
        a = a.lower()
        st = rec.get(a, {}).get('status', 'no record')
        if st.startswith('agree') or st == 'no record':
            add_extra(a, 'X8a_t3_strike_candidate' if a in strike else 'X8b_t3_debt_on_agreed',
                      'T3 %s: %s: %s' % (r['source'], r['unit'][:60], r['reason'][:160]), st)
# X9 catalog name still a stand-in while the code agrees (tracker's CAT_STANDIN reading)
CAT_STANDIN = re.compile(r"(?:_[0-9a-fA-F]{8}(?![0-9a-fA-F])|FUN_|DAT_|::void |Unproven|Virtual\d+|\bT::)")
for a, r in rec.items():
    if r.get('landed') == 'y' and r['status'] in ('agree_pdb', 'agree_std', 'agree_descriptive', 'agree_proc') and CAT_STANDIN.search(r.get('catalog', '')):
        add_extra(a, 'X9_catalog_standin_on_agreed', 'catalog %s' % r['catalog'][:120], r['status'])

# Pass 33 refused units: where each address is now
NA = 'rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming/NOT_APPLIED.tsv'
xl = collections.defaultdict(set)
for e in extra: xl[e['address']].add(e['family'].split('_')[0])
na_out, na_cnt = ['unit\taddress\tstatus_now\tlane_now\tfamily_now\treason'], collections.Counter()
for r in tsv(NA):
    a = r['address'].lower(); it = items.get(a)
    st = rec.get(a, {}).get('status', 'no record')
    ln = it['lane'] if it else ('TRUTH' if a in xl else '-')
    fam = it['family'] if it else ','.join(sorted(xl.get(a, ())))
    na_cnt[ln] += 1
    na_out.append('%s\t%s\t%s\t%s\t%s\t%s' % (r['unit'], a, st, ln, fam, r['reason'].replace('\t', ' ')[:300]))
open(os.path.join(P, 'NOT_APPLIED_DISPOSITION.tsv'), 'w').write('\n'.join(na_out) + '\n')

# Write
for d in glob.glob(P + '/assign/*/'):
    for f in glob.glob(d + '*.tsv'): os.remove(f)
by = collections.defaultdict(list)
for it in list(items.values()) + extra:
    by[(it['lane'], it['family'])].append(it)
cnt = collections.Counter(); famcnt = collections.Counter()
for (ln, fam), L in sorted(by.items()):
    famcnt[(ln, fam.split('_')[0])] += len(L)
    d = os.path.join(P, 'assign', ln.lower()); os.makedirs(d, exist_ok=True)
    lines = ['\t'.join(str(it[h]).replace('\t', ' ') for h in HDR) for it in sorted(L, key=lambda i: i['address'])]
    chunks, cur, size = [], [], 0
    for l in lines:
        if size + len(l) > 380000 and cur: chunks.append(cur); cur, size = [], 0
        cur.append(l); size += len(l) + 1
    chunks.append(cur)
    for i, c in enumerate(chunks):
        name = fam + ('.tsv' if len(chunks) == 1 else '.part%d.tsv' % (i + 1))
        open(os.path.join(d, name), 'w').write('\t'.join(HDR) + '\n' + '\n'.join(c) + '\n')
    cnt[(ln, 'open' if fam[0] not in 'X' and not fam.startswith('F2') else 'check')] += len(L)

# Rows, headers, reservations
lanerows = collections.defaultdict(set)
for it in items.values():
    if it['lane'] in ACTIVE:
        for r in it['rows_touched'].split(','):
            if r: lanerows[it['lane']].add(r)
allr = collections.Counter(r for ln in lanerows for r in lanerows[ln])
own = {r: ln for ln in lanerows for r in lanerows[ln] if allr[r] == 1}
hr = collections.defaultdict(set)
for r, (src, hs) in rows_idx.items():
    for h in hs: hr[h].add(r)
cxh = sorted(h for h, rs in hr.items() if any(own.get(r) == 'CODEX' for r in rs)
             and all(own.get(r) == 'CODEX' or r not in allr for r in rs))
out = ['kind\titem\tlane\tnote']
out += ['address\t%s\tCODEX\t%s' % (it['address'], it['family']) for it in sorted(items.values(), key=lambda i: i['address']) if it['lane'] == 'CODEX']
out += ['row\t%s\tCODEX\t' % r for r in sorted(own) if own[r] == 'CODEX']
out += ['header\trebuild/include/%s\tCODEX\tevery landed includer is a Codex-exclusive row or a row no lane touches' % h for h in cxh]
open(os.path.join(P, 'RESERVED.tsv'), 'w').write('\n'.join(out) + '\n')
shared = sorted(r for r in allr if allr[r] > 1)      # every multi-lane row; filter on the lanes column
open(os.path.join(P, 'SHARED_ROWS.tsv'), 'w').write('row\tsource\tlanes\n' + ''.join(
    '%s\t%s\t%s\n' % (r, rows_idx.get(r, ('',))[0], ','.join(sorted(ln for ln in lanerows if r in lanerows[ln]))) for r in shared))
# Owner units: one unit, one lane (header claim for engine classes)
units = collections.defaultdict(lambda: collections.Counter())
for it in items.values():
    if it['unit'] and it['lane'] in ACTIVE: units[it['unit']][it['lane']] += 1
open(os.path.join(P, 'OWNER_UNITS.tsv'), 'w').write('unit\tlane\trecords\n' + ''.join(
    '%s\t%s\t%d\n' % (u, ','.join(c), sum(c.values())) for u, c in sorted(units.items(), key=lambda kv: -sum(kv[1].values()))))
open(os.path.join(P, 'LANES.tsv'), 'w').write('family\tlane\n' + ''.join('%s\t%s\n' % kv for kv in sorted(LANE.items())))
summ = dict(counts={'%s/%s' % k: v for k, v in sorted(cnt.items())}, moves={'%s->%s' % k: v for k, v in sorted(moves.items())},
            split_units=sum(1 for c in units.values() if len(c) > 1),
            split_groups=split_groups, split_classes=split_classes, split_components=split_components,
            owner_units=len(units), components=len(comp),
            codex_exclusive_rows=sum(1 for r in own if own[r] == 'CODEX'),
            shared_rows=len(shared), shared_rows_with_codex=sum(1 for r in shared if r in lanerows['CODEX']),
            shared_rows_claude_only=sum(1 for r in shared if r not in lanerows['CODEX']), codex_headers=len(cxh),
            x3_names_at_many_addresses=x3_names, x3_addresses_all=x3_all,
            not_applied_now={k: v for k, v in sorted(na_cnt.items())},
            family_counts={ln: {f: n for (l2, f), n in sorted(famcnt.items()) if l2 == ln} for ln in sorted({l for l, _ in famcnt})})
open(os.path.join(P, 'ASSIGN_SUMMARY.json'), 'w').write(json.dumps(summ, indent=1) + '\n')
print(json.dumps(summ, indent=1))
