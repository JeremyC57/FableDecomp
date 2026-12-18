#!/usr/bin/env python3
"""map_to_decisions.py MAP_DIR OUT [--lane CODEX] [--tiers P3,P2,P1,LIB]: turn symbol-map rows into per-unit DECISIONS.tsv files.

Run from the root of a clean FullDecomp worktree: python3 -I map_to_decisions.py <symbol_map/out> <OUT> --lane A
For every OPEN record of the lane (plan5/assign/<lane>/*.tsv) whose map row has a proven tier and a name that differs from what the
tracker has, write one decision line. Output:
  OUT/ALL.tsv              address new_symbol basis evidence lane  (+ unit, family, shape, rows_touched as extra columns in PLAN.tsv)
  OUT/PLAN.tsv             one line per decision with the edit shape:
       binders   the row's own self spelling already is the name; only binder rows / table lines change
       token     only the name part changes (same calling convention, cv and parameter codes): apply_tokens.py + respell_batch.py
       signature the code after the name differs: a port (T3), not a rename
  OUT/units/<n>_<unit>.tsv DECISIONS.tsv per owner unit, largest first (units of >= 5 decisions are kit candidates)
It then runs plan5/tools/decisions_check.py --pending on ALL.tsv and writes OUT/decisions_check.log. It edits nothing.
"""
import sys, os, csv, gzip, glob, re, subprocess, collections, time
csv.field_size_limit(10 ** 9)
T0 = time.time()
MAP, OUT = sys.argv[1], sys.argv[2]
lane = sys.argv[sys.argv.index('--lane') + 1] if '--lane' in sys.argv else 'CODEX'
tiers = set((sys.argv[sys.argv.index('--tiers') + 1] if '--tiers' in sys.argv else 'P3,P2,P1,LIB').split(','))
P5 = 'rebuild/candidates/manual/naming/plan5'
os.makedirs(OUT + '/units', exist_ok=True)
m = {}
for f in sorted(glob.glob(MAP + '/map_part*.tsv.gz')):
    for r in csv.DictReader(gzip.open(f, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE): m[r['address']] = r
OPEN = {'standin', 'split_unknown', 'split_fixable', 'rtti_identified', 'rtti_conflict', 'split_pdb_multi', 'agree_unverified', 'catalog_standin'}
def tail(sym):      # the code after the qualified name
    i = sym.find('@@'); return sym[i + 2:] if i >= 0 else ''
plan = []
for f in sorted(glob.glob('%s/assign/%s/*.tsv' % (P5, lane.lower()))):
    for r in csv.DictReader(open(f, encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
        x = m.get(r['address'])
        if not x or x['tracker_status'] not in OPEN or x['tier'] not in tiers or not x['name']: continue
        new = x['name']; cur = r['self_symbol']
        if new.startswith('static '): continue          # an undecorated PDB static name is not a decision spelling
        shape = 'binders' if cur == new else 'token' if cur and tail(cur) == tail(new) else 'signature'
        basis = ('compiler' if new.startswith('??_') else 'sdk:vendor signature') if x['tier'] == 'LIB' else 'pdb'  # checked: decisions_check takes sdk:vendor signature for a vendor name no PDB set holds
        ev = 'symbol map %s: %s' % (x['tier'], x['sources'])
        plan.append((r['address'], new, basis, ev, lane, r['unit'] or 'address:' + r['address'], r['family'], shape, r['rows_touched'], x['tracker_status']))
with open(OUT + '/ALL.tsv', 'w') as f:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    for p in plan: f.write('\t'.join(p[:5]) + '\n')
with open(OUT + '/PLAN.tsv', 'w') as f:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\tunit\tfamily\tshape\trows_touched\ttracker_status\n')
    for p in plan: f.write('\t'.join(p) + '\n')
units = collections.defaultdict(list)
for p in plan: units[p[5]].append(p)
for n, (u, ps) in enumerate(sorted(units.items(), key=lambda kv: -len(kv[1]))):
    if len(ps) < 2 and n > 400: break
    with open('%s/units/%03d_%s.tsv' % (OUT, n, re.sub(r'[^A-Za-z0-9_]+', '_', u)[:60]), 'w') as f:
        f.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
        for p in ps: f.write('\t'.join(p[:5]) + '\n')
t1 = time.time()
chk = subprocess.run([sys.executable, P5 + '/tools/decisions_check.py', '--pending', OUT + '/ALL.tsv'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
open(OUT + '/decisions_check.log', 'w').write(chk.stdout)
fails = collections.Counter(l.split('\t')[1] for l in chk.stdout.splitlines() if l.startswith('FAIL'))
failed = {l.split('\t')[2] for l in chk.stdout.splitlines() if l.startswith('FAIL')}
c = collections.Counter(p[7] for p in plan); ok = collections.Counter(p[7] for p in plan if p[0] not in failed)
big = [(u, len(ps)) for u, ps in units.items() if len(ps) >= 5]
print('lane', lane, 'decisions', len(plan), 'shapes', dict(c), 'pass decisions_check', len(plan) - len(failed), dict(ok), 'fail kinds', dict(fails))
print('units', len(units), 'with >=5 decisions', len(big), 'holding', sum(n for _, n in big), 'seconds map', round(t1 - T0, 1), 'check', round(time.time() - t1, 1))
