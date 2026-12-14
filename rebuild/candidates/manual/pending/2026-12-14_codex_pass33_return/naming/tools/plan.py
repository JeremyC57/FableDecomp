# plan.py : from the sweep (data/sweep_rows.tsv, sweep_renames.tsv) -> the selected set, NOT_APPLIED, per-target consensus, name gate.
# Writes data/eligible.tsv (unit address), data/not_applied.tsv (unit address reason), data/targets.tsv (target base_status n_units
# old_spellings new_spellings pdb verdict), data/comment_map.tsv
import os, re, csv, json, collections, subprocess, sys
S = os.environ['S']; R = '/home/user/FableDecomp'; D = S + '/naming/data/'; LT = R + '/tools/decomp_pipeline/linux_lane/lane_tools'
P = R + '/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'
ANON = re.compile(r'\?A0x[0-9a-f]{8}')
def an(s): return ANON.sub('?A0x', s)
def nameset(f): return set(x for l in open(R + '/ghidra_out/' + f, errors='replace') if not l.startswith('#') for x in l.rstrip('\n').split('\t')[:2])
PD = {'E': nameset('egor_pdb_names.tsv'), 'F': nameset('fablewin_pdb_names.tsv'), 'D': set()}
for l in open(R + '/ghidra_out/egod_carved_names.tsv', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(q) > 2 and q[2] == '1' and '@std@@' not in q[0]: PD['D'].add(q[0])
PDA = {k: set(an(x) for x in v if '?A0x' in x) for k, v in PD.items()}
def pdb(s): return ''.join(k for k in 'EFD' if s in PD[k] or ('?A0x' in s and an(s) in PDA[k])) or '-'
def generated(s): return s.startswith(('$', '__', '??_C', '_')) or '@std@@' in s or s.startswith(('??_G', '??_E', '??_7', '??_8', '??_R', '??2@', '??3@', '??_U@', '??_V@', '??_H@', '??_I@', '??_L@', '??_M@'))
rows = list(csv.DictReader(open(D + 'sweep_rows.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
ren = list(csv.DictReader(open(D + 'sweep_renames.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
rec = json.load(open(S + '/naming/c32a/trk/rec.json'))
WIN = (0x00C20720, 0x00C21D50); CALLERS = {'00c10cd0', '00c11950', '00c12270', '00c12300', '00c12680', '00c239b0'}
def inwin(a):
    if a in CALLERS: return True
    try: return WIN[0] <= int(a, 16) <= WIN[1]
    except ValueError: return False
na = []; elig = {}
byaddr = collections.defaultdict(list)
for r in rows: byaddr[r['address']].append(r)
renby = collections.defaultdict(list)
for x in ren: renby[x['row']].append(x)
# non-landed units and units without a source
cen = list(csv.DictReader(open(P + 'verify/respell_census.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
swept = set(r['unit'] for r in rows)
for c in cen:
    u = c['unit_dir'] + '/' + c['unit']
    if c['landed'] != 'Y': na.append((u, c['target'], 'NOT_LANDED: the target row is not in the catalog (a new row, not an in-place respell)'))
    elif u not in swept: na.append((u, c['target'], 'NOT_SWEPT: no <addr>.cpp in the unit'))
refs = {l.split('\t')[0]: int(l.split('\t')[1]) for l in open(D + 'unit_refs.tsv').read().splitlines()[1:]}
OUTSIDE = {'respell/00eb5d50': 'SUPERSEDED: README_CLAUDE "Assassin Guard dialogue": replaced by owner-checks/guard-thanks63/full/00eb5d50 (a new build, not an in-place respell)'}
CSE = set(l.strip().lower().replace('0x', '') for l in open(R + '/rebuild/candidates/manual/batches/2026-12-14_landing_c33_csoundevent/rows.txt') if l.strip())
G01 = {'006ca400', '00784260', '00890a20', '00784690', '00890a80'}
dupsel = {}
for a, rs in byaddr.items():
    good = []
    for r in rs:
        u = r['unit']
        if a in CSE: na.append((u, a, 'CSOUNDEVENT_LANDED: the row was relanded by batch 2026-12-14_landing_c33_csoundevent; the unit predates that text')); continue
        if a in G01: na.append((u, a, 'LANDED_G01: applied (minimal-edit form) with naming group g01, commit 9ffe9bfe97')); continue
        if u in OUTSIDE: na.append((u, a, OUTSIDE[u])); continue
        try: utxt = open(P + u + '/' + a + '.cpp', errors='replace').read()
        except OSError: utxt = ''
        if re.search(r'#include\s+"\.\./', utxt): na.append((u, a, 'PACKAGE_RELATIVE_INCLUDE: the unit source includes a sibling unit file by a path relative to the package (' + re.search(r'#include\s+"(\.\./[^"]*)"', utxt).group(1) + '); it only compiles inside the package layout')); continue
        if u.startswith('rows/00e20600/respell/'): na.append((u, a, 'OUTSIDE_SELECTION: README_CLAUDE "Escort Trader registration": the proposals under rows/00e20600/respell are outside the selection')); continue
        if refs.get(u, 0) == 0:
            # Codex cannot certify the uncited units as a set (codex_answers, 2026-12-14): each stands on its own evidence only:
            # object SAME and every new spelling in a PDB set or compiler / STL generated (coordinator-accepted rule)
            nn = [n for x in renby[a] for n in x['new'].split(' | ') if n] + ([r['new_self']] if r['new_self'] else [])
            weak = [n for n in nn if pdb(n) == '-' and not generated(n)]
            if weak: na.append((u, a, 'UNCITED_NEEDS_DESCRIPTIVE: no selection table or note of the return cites this unit, and it would bind a name that is in no PDB set (' + weak[0][:120] + '); uncited units are applied only on PDB-proven names')); continue
        if refs.get(u, 0) == 0 and os.environ.get('PHASE', '1') == '1': na.append((u, a, 'UNREFERENCED_PHASE2: staged after the referenced units (coordinator 2026-12-14: include them, same gates). No selection table or note of the return cites this unit (REPLACEMENTS, CONFLICT_REVIEW, PENDING / JOINT / LIVE_PRIOR callers, DESCRIPTIVE_SOURCES, REGISTRY_*, SCRIPT_SELECTION, REQUIRES, row notes); a record does not authorise a rename')); continue
        if inwin(a) or any(inwin(x['target']) for x in renby[a]): na.append((u, a, 'CSOUNDEVENT_WINDOW: row or a renamed target in 0x00C20720..0x00C21D50 or one of its six callers (the CSoundEvent unit, landed by the coordinator)')); continue
        if r['objcmp'] != 'SAME': na.append((u, a, f"NOT_SAME: objcmp {r['objcmp']} against HEAD's object (new grade {r['new_grade']}); the unit changes code, not only names")); continue
        if 'MATCH' not in r['new_grade'] and r['new_grade'] != 'HEADER_POLICY': na.append((u, a, f"GRADE: new grade {r['new_grade']}")); continue
        good.append(r)
    if len(good) > 1:
        # two units for one landed row: both SAME against HEAD, so they differ in names only; prefer the top-level respell/ unit
        good.sort(key=lambda r: (not r['unit'].startswith('respell/'), r['unit']))
        for r in good[1:]: na.append((r['unit'], a, f"DUPLICATE_TARGET: {good[0]['unit']} chosen for this row (top-level respell unit; the swept variant is the first listed in the census)"))
        dupsel[a] = good[0]['unit']
    if good: elig[a] = good[0]
# NOTE: the sweep holds one object per address per chunk dir; the duplicate chunk holds the second variant
tg = collections.defaultdict(lambda: dict(units=set(), old=set(), new=set()))
for a, r in elig.items():
    for x in renby[a]:
        if x['row'] != a: continue
        t = tg[x['target']]; t['units'].add(a)
        t['old'].update(o for o in x['old'].split(' | ') if o); t['new'].update(n for n in x['new'].split(' | ') if n)
out = ['target\tbase_status\tn_units\told\tnew\tnew_pdb\told_pdb\tverdict']
bad_t = {}
for t in sorted(tg):
    v = tg[t]; news = sorted(set(an(n) for n in v['new'])); st = rec.get(t, {}).get('status', '-')
    verdict = []
    real_new = sorted(v['new'])
    if len(news) > 1: verdict.append('TWO_NEW_SPELLINGS')
    for n in real_new:
        if pdb(n) == '-':
            if any(pdb(o) != '-' for o in v['old']): verdict.append('PDB_REPLACED_BY_NON_PDB')
            elif not generated(n): verdict.append('NEW_NOT_PDB')
        elif any(pdb(o) != '-' and an(o) != an(n) for o in v['old']):
            verdict.append('PDB_TO_OTHER_PDB' + ('_FROM_AGREE' if st == 'agree_pdb' else ''))
    out.append('\t'.join([t, st, str(len(v['units'])), ' | '.join(sorted(v['old'])), ' | '.join(real_new), ','.join(pdb(n) for n in real_new), ','.join(pdb(o) for o in sorted(v['old'])), ';'.join(sorted(set(verdict))) or 'OK']))
    if verdict: bad_t[t] = sorted(set(verdict))
ACCEPT = {  # reviewed 2026-12-14 (naming/NAME_REVIEW.md)
 '00aed140', '00aed1e0', '006c5920', '009e6530', '00cbd510', '00447a20', '00447ab0', '00447ad0', '00447af0', '00447b10', '00447b30', '00447b50', '00447b70', '00447b90',
 '00550820', '005508b0', '0070fe30', '00a3a360'}
ONE = {'0099a300': '??1CBaseClassNonCopyable@@MAE@XZ'}   # one address, one name
# anonymous-namespace names: the hash must be retail's (a PDB spelling or an existing table spelling), never the scratch compile's
tabsp = collections.defaultdict(set)
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) >= 3: tabsp[q[1]].add(q[0])
PDX = {}
for k in 'EFD':
    for x in PD[k]:
        if '?A0x' in x: PDX.setdefault(an(x), set()).add(x)
anon_map = {}
held_rows = {}
for t in sorted(tg):
    v = tg[t]
    for n in v['new']:
        if '?A0x' not in n: continue
        c = PDX.get(an(n), set()) | set(s for s in tabsp[t] if an(s) == an(n))
        if len(c) == 1: anon_map[(t, an(n))] = next(iter(c))
        else:
            for a in v['units']: held_rows.setdefault(a, f"ANON_HASH: {n[:90]} at {t}: {len(c)} retail spellings of this anonymous-namespace name (PDB sets + table); the hash of a scratch compile is not a name")
    if t in bad_t and t not in ACCEPT and set(bad_t[t]) - {'NEW_NOT_PDB'}:
        if t in ONE:
            for a in v['units']:
                mine = set(n for x in renby[a] if x['target'] == t for n in x['new'].split(' | ') if n)
                if mine - {ONE[t]}: held_rows.setdefault(a, f"NAME_REVIEW {t}: binds {sorted(mine)[0][:80]}; the address keeps {ONE[t]} (both PDBs; one address, one name)")
        else:
            for a in v['units']: held_rows.setdefault(a, f"NAME_REVIEW {t} {';'.join(bad_t[t])}: {' | '.join(sorted(v['old']))[:140]} -> {' | '.join(sorted(v['new']))[:140]}")
for a, why in held_rows.items():
    na.append((elig[a]['unit'], a, why)); del elig[a]
open(D + 'anon_map.tsv', 'w').write(''.join(f'{t}\t{k}\t{v}\n' for (t, k), v in sorted(anon_map.items())))
open(D + 'targets.tsv', 'w').write('\n'.join(out) + '\n')
open(D + 'eligible.tsv', 'w').write(''.join(f"{r['unit']}\t{a}\n" for a, r in sorted(elig.items())))
open(D + 'not_applied.tsv', 'w').write('unit\taddress\treason\n' + ''.join('\t'.join(x) + '\n' for x in sorted(set(na))))
print(len(rows), 'swept units;', len(elig), 'eligible rows;', len(set(na)), 'not applied'); print(collections.Counter(x[2].split(':')[0].split(' ')[0] for x in set(na)))
print(len(tg), 'renamed addresses;', collections.Counter(v for l in out[1:] for v in l.split('\t')[-1].split(';')))
print('base status of renamed addresses:', collections.Counter(l.split('\t')[1] for l in out[1:]))
# comment map: old leaf name -> new leaf name per row (qname), for the hybrid comment update
syms = sorted(set(s for x in ren for s in (x['old'].split(' | ') + x['new'].split(' | ')) if s.startswith('?')))
qn = {}
for i in range(0, len(syms), 400):
    o = subprocess.run(['python3', LT + '/c32x/tools/qname.py'] + syms[i:i + 400], capture_output=True, text=True).stdout.splitlines()
    for s, l in zip(syms[i:i + 400], o): qn[s] = (l.split('\t') + [''])[:2]
PDBCLS = set(c for k in PD for s in PD[k] for c in re.findall(r'@(\w+)@@', s))
cm = []
for x in ren:
    o = x['old'].split(' | '); n = x['new'].split(' | ')
    if len(o) != 1 or len(n) != 1 or o[0] not in qn or n[0] not in qn: continue
    (oc, on), (nc, nn) = qn[o[0]], qn[n[0]]
    if oc and nc and oc != nc and re.fullmatch(r'\w+', oc) and re.fullmatch(r'[\w:]+', nc) and (re.search(r'_Retail$|_[0-9a-fA-F]{8}$|Methods$', oc)): cm.append((x['row'], oc, nc))
    elif oc and nc and oc != nc and re.fullmatch(r'\w{5,}', oc) and re.fullmatch(r'[\w:]+', nc) and oc not in PDBCLS: cm.append((x['row'], oc, nc))   # a made-up class (in no PDB name)
    if on and nn and on != nn and re.fullmatch(r'\w{6,}', on) and re.fullmatch(r'\w+', nn): cm.append((x['row'], on, nn))
open(D + 'comment_map.tsv', 'w').write(''.join('\t'.join(c) + '\n' for c in sorted(set(cm))))
print(len(set(cm)), 'comment-map entries')

# one-source names from the GameCODA 2.10 SDK (coordinator 2026-12-14): a non-PDB new spelling with no Codex / registry descriptive line
# whose decorated symbol is in an SDK library gets a line (basis one-source:gamecoda-sdk) and, on its own row, a // Descriptive: mark
gc = dict(l.rstrip('\n').split('\t') for l in open(D + 'gamecoda_syms.tsv'))
cdesc = set((l.split('\t')[0].lower(), l.split('\t')[1]) for l in open(P + 'DESCRIPTIVE.tsv').read().splitlines()[1:])
rdesc = set((l.split('\t')[0], l.split('\t')[1]) for l in open(R + '/rebuild/oracles/descriptive_names.tsv').read().splitlines()[1:] if '\t' in l)
ex = {}; mark = {}
for x in ren:
    for n in x['new'].split(' | '):
        if not n or pdb(n) != '-' or generated(n) or '?A0x' in n or (x['target'], n) in cdesc or (x['target'], n) in rdesc: continue
        if n in gc:
            ex[(x['target'], n)] = f"{x['target']}\t{n}\tone-source:gamecoda-sdk\tthe decorated symbol is in the GameCODA 2.10 SDK libraries ({gc[n]}; docs/BUILDING.md GameCODA); the body reproduces HEAD's object (Codex pass 33 unit {x['row']})"
            if x['kind'] == 'self': mark[x['row']] = f"{n.split('@')[0].lstrip('?')}: name from the GameCODA 2.10 SDK ({gc[n]}); no Fable PDB has it (one source)."
open(D + 'desc_extra.tsv', 'w').write(''.join(v + '\n' for v in ex.values()))
open(D + 'descmark.tsv', 'w').write(''.join(f'{a}\t{v}\n' for a, v in sorted(mark.items())))
print(len(ex), 'GameCODA descriptive lines;', len(mark), 'marks')
