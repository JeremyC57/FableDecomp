#!/usr/bin/env python3
"""hp_sample.py ROUND SEED N [--exclude FILE...]: draw a random held-out sample of open header-port rows (coordinator-owned acceptance test).
Population = open naming records (current naming status, regenerated into $S/hp_samples/status_<ROUND>) owned by the Claude producers
(plan5/assign a, b, c), self is a class member (not a template, not compiler-generated ??_G/??_E, not an operator), and the class has a
shared header engine/<Class>.h or engine/<NS>_<Class>.h. Rows in committed, unlanded kits and in earlier samples (--exclude) are left out.
Writes $S/hp_samples/round<ROUND>.tsv (address, lane, status, self_symbol, class, header) and prints the population size."""
import csv, glob, os, random, re, subprocess, sys
csv.field_size_limit(10 ** 9)
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; R = '/home/user/FableDecomp'
rnd, seed, n = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
excl = set()
if '--exclude' in sys.argv:
    for f in sys.argv[sys.argv.index('--exclude') + 1:]:
        excl |= {l.split('\t')[0] for l in open(f) if l.strip() and not l.startswith('address')}
out = '%s/hp_samples' % S; st = '%s/status_%s' % (out, rnd); os.makedirs(st, exist_ok=True)
subprocess.run(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', st], cwd=R, check=True, capture_output=True)
names = {r['address']: r for r in csv.DictReader(open(st + '/NAMES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
OPENS = {'standin', 'split_unknown', 'split_fixable', 'rtti_identified', 'rtti_conflict', 'split_pdb_multi', 'catalog_standin'}
hdrs = {os.path.basename(p)[:-2] for p in glob.glob(R + '/rebuild/include/engine/*.h')}
# rows of committed kits that have not landed (pending dirs) are in flight: leave them out
pend = set()
for f in glob.glob(R + '/rebuild/candidates/manual/pending/*/*/OWNERS.tsv'):
    kit = f.split('/')[-2]
    if subprocess.run(['git', '-C', R, 'log', '-1', '--format=%h', '--grep', 'kit %s)' % kit], capture_output=True, text=True).stdout.strip():
        continue
    pend |= {l.split('\t')[0].lower().replace('0x', '') for l in open(f) if l.strip()}
pop = []
for lane in 'abc':
    for f in sorted(glob.glob(R + '/rebuild/candidates/manual/naming/plan5/assign/%s/*.tsv' % lane)):
        for r in csv.DictReader(open(f, encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
            a = r['address']; x = names.get(a)
            if not x or x.get('status') not in OPENS or a in excl or a in pend: continue
            sym = r.get('target_or_best') or r.get('self_symbol') or ''
            if not sym.startswith('?') or sym.startswith(('??_G', '??_E', '??$', '??_7')) or re.match(r'\?\?[0-9A-Z_]', sym) and not sym.startswith(('??0', '??1')):
                continue
            m = re.match(r'\?+[0-9]?([A-Za-z_0-9]+)@((?:[A-Za-z_0-9]+@)*)@', sym)
            if not m or '?$' in sym.split('@@')[0]: continue
            parts = [p for p in m.group(2).split('@') if p]
            if not parts: continue
            cls = '::'.join(reversed(parts))
            h = [c for c in (parts[0], '_'.join(reversed(parts))) if c in hdrs]
            if not h: continue
            pop.append((a, lane, x['status'], sym, cls, 'engine/%s.h' % h[0]))
pop = sorted(set(pop))
pick = random.Random(seed).sample(pop, min(n, len(pop)))
with open('%s/round%s.tsv' % (out, rnd), 'w') as w:
    w.write('address\tlane\tstatus\tself_symbol\tclass\theader\n')
    for p in sorted(pick): w.write('\t'.join(p) + '\n')
print('population', len(pop), 'sample', len(pick), '->', '%s/round%s.tsv' % (out, rnd))
