#!/usr/bin/env python3
"""lines.py OUT [--all]: regenerate the einit_anchors `P` lines (P4B_TOOLS_PROC, PLAN4 ruling R10) from the PDB object lists and the
pool, at the tree root (run from it). No build.

1. place.py (the order-only placement) with WITHHOLD=1: a row is pinned only by order (BRACKET / NEAR), never by its own current name;
   then again with the PROVEN rows added as anchors (EXTRA_ANCH), until the PROVEN set stops changing (R10 (1): proven = placement with
   the row's own name withheld).
2. Filter: PROVEN, basis order_only, scope anonymous, X in exactly one object in Ego_r and in FableWin (basis `+unique`), and X equal to
   the hash-stripped source name of the datum symbol the initializer row binds in reloc_bindings.tsv now.
3. One `P` line per row: `row P egor_object X fablewin_object datum_symbol(hash stripped) row_sha1(now) basis`, then naming_status's own
   line check (proc_anchor_line) on it; a line that fails it is reported, not written.
Writes OUT/P3_IDENTITY.pass<n>.tsv, OUT/EINIT_ANCHORS.tsv (kit form: the oracle's header and lines) and OUT/LINES.log. --all also
lists the proven rows the filter drops, with the reason."""
import csv, os, re, subprocess, sys, collections
OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
ROOT = os.getcwd(); HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline')); sys.dont_write_bytecode = True
import naming_status as NS
log = open(os.path.join(OUT, 'LINES.log'), 'w')
def say(*a):
    print(*a); print(*a, file=log)
env = dict(os.environ, WITHHOLD='1', DPANCH=os.path.join(HERE, 'dp_anchors.tsv'), PYTHONDONTWRITEBYTECODE='1')
env.pop('EXTRA_ANCH', None)
prev, n = None, 0
while True:
    n += 1; od = os.path.join(OUT, 'pass%d' % n)
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'place.py'), ROOT, os.path.join(HERE, 'p3_pool.tsv'), od], env=env, capture_output=True, text=True)
    if r.returncode: say(r.stdout, r.stderr); sys.exit('place.py failed')
    rows = list(csv.DictReader(open(os.path.join(od, 'P3_IDENTITY.tsv')), delimiter='\t'))
    os.replace(os.path.join(od, 'P3_IDENTITY.tsv'), os.path.join(OUT, 'P3_IDENTITY.pass%d.tsv' % n)); os.rmdir(od)
    proven = sorted((x['init'], x['egor_object'], x['X']) for x in rows if x['identity'] == 'PROVEN')
    say('pass %d: PROVEN %d (%s)' % (n, len(proven), r.stdout.strip().splitlines()[-1]))
    if proven == prev or n >= 6: break
    prev = proven
    ea = os.path.join(OUT, 'extra_anchors.tsv'); open(ea, 'w').write(''.join('\t'.join(p) + '\n' for p in proven)); env['EXTRA_ANCH'] = ea
if proven != prev: sys.exit('placement did not converge in 6 passes')
ent = NS.landed_rows()
tab = collections.defaultdict(lambda: collections.defaultdict(set))
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: tab[q[2].lower()][q[1].lower()].add(q[0])
hdr = open('rebuild/oracles/einit_anchors.tsv', encoding='utf-8').read().splitlines()[0]
out, drop = [], []
for x in rows:
    if x['identity'] != 'PROVEN': continue
    a, X = x['init'], x['X']
    why = []
    if not x['basis'].startswith('order_only'): why.append('basis ' + x['basis'])
    if x['scope'] != 'anonymous': why.append('scope ' + x['scope'])
    if not x['basis'].endswith('+unique'): why.append('X not unique in both PDB lists')
    sy = {NS.anon_strip(s) for s in tab.get(a, {}).get(x['datum'], ())}
    if len(sy) != 1: why.append('the initializer binds %d spellings at the datum %s' % (len(sy), x['datum']))
    ds = sy.pop() if len(sy) == 1 else ''
    if ds and NS.datum_key(ds) != X: why.append('current name %s != X' % NS.datum_key(ds))
    if why: drop.append((a, X, '; '.join(why))); continue
    h = NS.row_sha1(ent[a]['Source']) if a in ent else ''
    walk = x['walk']
    line = [a, 'P', x['egor_object'], X, x['fablewin_object'], ds, h,
            'R10 P4B_TOOLS_PROC lines.py: order-only %s, own name withheld; X unique in Ego_r and FableWin, same basename and ordinal; '
            'datum %s (thunk %s)' % (walk, x['datum'], x['thunk'])]
    _, _, _, bad = NS.proc_anchor_line(line, ent)
    if bad: drop.append((a, X, 'line check: ' + bad)); continue
    out.append(line)
out.sort()
with open(os.path.join(OUT, 'EINIT_ANCHORS.tsv'), 'w', encoding='utf-8') as f:
    f.write(hdr + '\n' + ''.join('\t'.join(l) + '\n' for l in out))
say('lines %d, proven rows dropped by the filter %d' % (len(out), len(drop)))
for l in out: say('LINE', l[0], l[3], l[5])
if '--all' in sys.argv:
    for d in sorted(drop): say('DROP', *d)
