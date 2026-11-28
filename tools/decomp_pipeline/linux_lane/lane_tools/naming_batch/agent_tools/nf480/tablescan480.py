#!/usr/bin/env python3
"""tablescan480.py prep <batch> | release <batch>: the ref_scan census for a batch's OLD spellings (reloc_bindings misses live bindings,
NF453). prep: for each old symbol of renames.tsv, the candidate rows ref_scan.py will compile (landed sources naming the identifier as a
whole word, ref_scan's own regex), minus the batch rows that rename it. Free candidates are locked (lock.sh, NF480) for the compile; a
candidate held by another owner is excluded from the compile and listed in work/<b>_refscan_heldout.tsv (its line is then kept: no delete).
Writes work/<b>_refsyms.tsv (ref_scan input: symbol<TAB>excluded rows) and work/<b>_refscan_locked.txt. release: releases those locks
(rows that are also batch rows keep theirs). Each locked candidate's source and test get a clang precheck here (an earlier call than
the ref_scan compile); a failure (outside VC7.1 headers) excludes it and keeps the line."""
import sys, os, re, csv, subprocess, collections
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; S = os.environ['S']
LOCK = R + '/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh'
mode, b = argv[:2]; B = A + '/batches/' + b
rows = set(open(B + '/rows.txt').read().split())
if mode == 'release':
    for a in open(A + '/work/%s_refscan_locked.txt' % b).read().split():
        if a not in rows: subprocess.run(['bash', LOCK, 'NF480', a, 'release'], capture_output=True)
    sys.exit()
ren = [l.rstrip('\n').split('\t') for l in open(B + '/renames.tsv') if l.strip()]
ent = ns.landed_rows(); text = {}
os.chdir(R)
for a, e in ent.items():
    try: text[a] = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read()
    except OSError: pass
by = collections.defaultdict(set)
for a, old, new, t in ren: by[old].add(a)
locked, held, out = [], [], []
for s, ex in by.items():
    m = re.match(r'\?([^@?]+)@', s) or re.match(r'\?\?(?:_[0-9A-Z]|[0-9A-Z])([A-Za-z_]\w*)@', s) or re.match(r'_?([A-Za-z_]\w*)', s)
    w = re.compile(r'(?<![\w])' + re.escape(m.group(1)) + r'(?![\w])')
    c = [a for a, t in text.items() if a not in ex and w.search(t)]
    exl = set(ex)
    if len(c) > 80:   # ref_scan's --cap: TOO_MANY, nothing compiled or locked; the line is kept (no delete)
        out.append('%s\t%s' % (s, ','.join(sorted(exl)))); held.append((s, 'TOO_MANY', '%d sources' % len(c))); continue
    for a in c:
        if a in rows or a in locked: continue
        # coordinator 2026-11-28 round 2: census compiles take NO locks (read-only HEAD compiles); lock only rows you change
        if os.environ.get('CENSUS_LOCKS') == '1':
            r = subprocess.run(['bash', LOCK, 'NF480', a], capture_output=True, text=True, env=dict(os.environ, S=S))
            if not r.stdout.startswith('OK'): exl.add(a); held.append((s, a, r.stdout.strip())); continue
            locked.append(a)
        # precheck (clang, NOWCHAR) of the candidate's landed source and test in this earlier call; a failure keeps the line
        e = ent[a]; ok = True
        for f in ['rebuild/src/compiled/' + e['Source']] + (['rebuild/tests/' + e['TestSource']] if e.get('TestSource') else []):
            q = subprocess.run([sys.executable, A + '/tools/nf.py', 'pre', 'C_' + a, R + '/' + f, 'nw'], capture_output=True, text=True).stdout
            if ' PASS' not in q: ok = False   # a VC7.1-header-only clang failure would need a cl /Zs (D1): excluded instead
        if not ok: exl.add(a); held.append((s, a, 'precheck failed (census compile skipped)'))
    out.append('%s\t%s' % (s, ','.join(sorted(exl))))
open(A + '/work/%s_refsyms.tsv' % b, 'w').write('\n'.join(out) + '\n')
open(A + '/work/%s_refscan_locked.txt' % b, 'w').write('\n'.join(locked) + '\n')
open(A + '/work/%s_refscan_heldout.tsv' % b, 'w').write(''.join('\t'.join(x) + '\n' for x in held))
print('symbols', len(out), 'locked for census', len(locked), 'held elsewhere', len(held))
