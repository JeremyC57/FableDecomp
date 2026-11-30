#!/usr/bin/env python3
"""finalize481.py <batch> [--fold-only]: (--fold-only: fold an earlier <b>_hold split back into <b> and stop; refin481.sh uses it) collect the gates of one batch and split it into ACCEPT rows (batches/<b>) and HOLD rows (batches/<b>_hold).
A row is ACCEPT only when: vland HEAD and new grades are equal, MATCH / RELOCATION_MATCH, test PASS on both (work/vland_<b>{h,n}.log);
objgate ALL_EQ (evidence/objgate_summary.tsv); name_gate NO_WORSE (evidence/namegate_summary.tsv); pk OK (evidence/pk_summary.txt);
xrcheck OK (evidence/xrcheck.txt after xr2_438); not in HOLD.tsv (tablefix481). The batch-level /FORCE link verdict
(evidence/linkverdict.txt) must be PASS or every row is held.
Writes RESULTS.tsv (address verdict old new reason; old = new = the row's unchanged self symbol, reason ends `; target <addr>[,<addr>]`),
SELF_SYMBOLS.tsv (address symbol status leaf_given current_line), head/payload.json (the HEAD payload of the ACCEPT rows, from
work/p_<b>h; the oracle stays in work/), rows.txt / renames.tsv narrowed to the ACCEPT rows; HOLD rows move to <b>_hold with a RESULTS
line each (verdict HOLD) and their reason."""
import sys, os, re, csv, json, shutil, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
b = sys.argv[1]; B = W + '/batches/' + b; E = B + '/evidence'
hb0 = B + '_hold'
if os.path.exists(hb0 + '/rows.txt'):   # re-finalize: fold an earlier split back in first
    back = open(hb0 + '/rows.txt').read().split()
    for a in back:
        for d in ('rows/%s.cpp', 'orig/rows/%s.cpp', 'orig/tests/%s_test.cpp'):
            if os.path.exists(hb0 + '/' + d % a): shutil.move(hb0 + '/' + d % a, B + '/' + d % a)
    rr = open(B + '/rows.txt').read().split(); open(B + '/rows.txt', 'w').write(''.join(x + '\n' for x in sorted(set(rr) | set(back))))
    rn = open(B + '/renames.tsv').read() + open(hb0 + '/renames.tsv').read(); open(B + '/renames.tsv', 'w').write(rn)
    for f in ('rows.txt', 'renames.tsv', 'RESULTS.tsv'):
        if os.path.exists(hb0 + '/' + f): os.remove(hb0 + '/' + f)
if '--fold-only' in sys.argv: sys.exit(0)
rows = open(B + '/rows.txt').read().split()
ren = [r for r in csv.reader(open(B + '/renames.tsv'), delimiter='\t') if r]
def grades(k):
    g = {}
    for l in open(W + '/work/vland_%s%s.log' % (b, k), errors='replace'):
        # the per-row line is `<addr>   <grade> <test>   <name>` at column 0; the WINS summary repeats `  <addr> <grade> <name>` (skipped)
        m = re.match(r'^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|DIFFER\S*|COMPILE\S*|SRC_FAIL|TCC_FAIL|LINK\S*|FAIL\S*|NO_\S+)\s+(\S+)', l)
        if m: g.setdefault(m.group(1), (m.group(2), m.group(3)))
    return g
gh, gn = grades('h'), grades('n')
og = {l.split('\t')[0]: l.split('\t')[1] for l in open(E + '/objgate_summary.tsv').read().splitlines() if '\t' in l}
ng = {}
if os.path.exists(E + '/namegate_summary.tsv'):
    for l in open(E + '/namegate_summary.tsv').read().splitlines()[1:]:
        f = l.split('\t'); ng[f[0]] = (f[-1], f[1], f[2])
pk = {l.split('\t')[0]: l.split('\t')[2] for l in open(E + '/pk_summary.txt').read().splitlines() if l.count('\t') >= 2}
xr = collections.defaultdict(list)
for l in open(E + '/xrcheck.txt').read().splitlines():
    f = l.split('\t')
    if len(f) > 1: xr[f[0]].append(f[1])
hold_t = {}
if os.path.exists(B + '/HOLD.tsv'):
    for l in open(B + '/HOLD.tsv').read().splitlines()[1:]:
        f = l.split('\t'); hold_t[f[0]] = f[3]
lv = open(E + '/linkverdict.txt').read()
linkok = ': ' in lv and lv.split('\n')[0].rstrip().endswith('PASS')
ss = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().splitlines()[1:]:
    f = l.split('\t'); ss[f[0]] = l
forced = {}   # batches/PULLED.tsv lines for this batch (a rule found after the batch was gated, e.g. NF281 D1 friends): HOLD
if os.path.exists(W + '/batches/PULLED.tsv'):
    for l in csv.reader(open(W + '/batches/PULLED.tsv'), delimiter='\t'):
        if l and l[0] == b: forced[l[1]] = l[2]
acc, hold = [], []
for a in rows:
    why = []
    h, n = gh.get(a), gn.get(a)
    if not h or not n: why.append('vland grade missing (%s / %s)' % (h, n))
    else:
        if h != n: why.append('vland HEAD %s v new %s' % (h, n))
        if not n[0].startswith(('MATCH', 'RELOCATION_MATCH')) or n[1] != 'PASS': why.append('new grade %s %s' % n)
    if og.get(a) != 'ALL_EQ': why.append('objgate %s' % og.get(a))
    if a in ng and ng[a][0] != 'NO_WORSE': why.append('name_gate %s (%s -> %s FAIL lines)' % ng[a])
    if a not in ng: why.append('name_gate not run')
    if pk.get(a) != 'OK': why.append('pk %s' % pk.get(a))
    if not xr.get(a) or any(x != 'OK' for x in xr[a]): why.append('xrcheck %s' % xr.get(a))
    if a in hold_t: why.append(hold_t[a])
    if a in forced: why.append(forced[a])
    if not linkok: why.append('batch /FORCE link verdict not PASS')
    (hold if why else acc).append((a, '; '.join(why)))
def selfsym(a):
    if a in ss: return ss[a].split('\t')[1]
    src = open(B + '/rows/%s.cpp' % a, encoding='utf-8', errors='replace').read()
    m = re.search(r'^// Leaf:\s*(\S+)', src, re.M); return m.group(1) if m else ''
def reason(a):
    rr = [r for r in ren if r[0] == a]
    return ('NF489 %s: callee-only respell (the row keeps its own symbol): %s; vland HEAD %s %s / new %s %s; objgate ALL_EQ under exactly '
            'these renames, .drectve equal; name_gate NO_WORSE; pk 0 new NEQ; xrcheck OK; r449d strict: no PASS -> HEADER_POLICY flip; callee targets %s') % (
        b, ' | '.join('%s -> %s' % (r[1], r[2]) for r in rr), gh[a][0], gh[a][1], gn[a][0], gn[a][1], ','.join(sorted({r[3] for r in rr})))
hb = B + '_hold'
if hold:
    for d in ('rows', 'orig/rows', 'orig/tests'): os.makedirs(hb + '/' + d, exist_ok=True)
    with open(hb + '/RESULTS.tsv', 'w') as o:
        o.write('address\tverdict\told\tnew\treason\n')
        for a, why in hold:
            o.write('%s\tHOLD\t%s\t%s\t%s\n' % (a, selfsym(a), selfsym(a), why))
            for src, dst in (('rows/%s.cpp' % a, 'rows/%s.cpp' % a), ('orig/rows/%s.cpp' % a, 'orig/rows/%s.cpp' % a), ('orig/tests/%s_test.cpp' % a, 'orig/tests/%s_test.cpp' % a)):
                if os.path.exists(B + '/' + src): shutil.move(B + '/' + src, hb + '/' + dst)
    open(hb + '/rows.txt', 'w').write(''.join(a + '\n' for a, _ in hold))
    with open(hb + '/renames.tsv', 'w') as o:
        for r in ren:
            if r[0] in {a for a, _ in hold}: o.write('\t'.join(r) + '\n')
keep = [a for a, _ in acc]
open(B + '/rows.txt', 'w').write(''.join(a + '\n' for a in keep))
open(B + '/renames.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in ren if r[0] in keep))
with open(B + '/RESULTS.tsv', 'w') as o:
    o.write('address\tverdict\told\tnew\treason\n')
    for a in keep: o.write('%s\tACCEPT\t%s\t%s\t%s\n' % (a, selfsym(a), selfsym(a), reason(a)))
with open(B + '/SELF_SYMBOLS.tsv', 'w') as o:
    o.write('address\tsymbol\tstatus\tleaf_given\tcurrent_line\n')
    for a in keep:
        src = open(B + '/rows/%s.cpp' % a, encoding='utf-8', errors='replace').read(); m = re.search(r'^// Leaf:\s*(\S+)', src, re.M)
        o.write('%s\t%s\t%s\t%s\t%s\n' % (a, selfsym(a), gn[a][0], m.group(1) if m else '', ss.get(a, '').replace('\t', ' | ')))
os.makedirs(B + '/head', exist_ok=True)
p = json.load(open(W + '/work/p_%sh/payload.json' % b))
p['result']['authored'] = [x for x in p['result']['authored'] if x['address'] in keep]
json.dump(p, open(B + '/head/payload.json', 'w'))
# HOLD rows are not handed back as changed: release their NF481 locks (coordinator 2026-11-28: lock only rows you hand back)
import subprocess
for a, _ in hold:
    subprocess.run(['bash', '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh', 'NF512', a, 'release'], capture_output=True)
# a re-finalize can turn an earlier HOLD (lock released) into ACCEPT: re-claim, and report any ACCEPT row whose lock is not NF481's
for a in sorted(keep):
    r = subprocess.run(['bash', '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh', 'NF512', a], capture_output=True, text=True)
    if not r.stdout.startswith('OK'): print('  LOCK_LOST', a, r.stdout.strip())
print(b, 'ACCEPT', len(keep), 'HOLD', len(hold))
for a, why in hold: print('  HOLD', a, why[:200])
