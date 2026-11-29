#!/usr/bin/env python3
"""status488.py: STATUS.tsv (address class method route status reason) for every pool row NF490 touched (batch rows from RESULTS.tsv; the
(c) census holds; the generator / pilot runs work/port_<gen>.tsv) and TRIAGE.tsv (the 48 GENERATOR/LAYOUT rows of NF486's ROW_BLOCKERS by
cause, work/gen_split.tsv, with the NF490 sub-cause and outcome)."""
import os, csv, re
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/'
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + 'input/SELF_FLIP_POOL.tsv')}
tri = {r['address']: r for r in csv.DictReader(open(A + 'input/TRIAGE.tsv'), delimiter='\t')}
def cm(a):
    m = re.match(r'\?(\w+)@((?:\w+@)*?)@', pool[a][1]); return '::'.join(reversed(m.group(2).rstrip('@').split('@'))), m.group(1)
st = {}
def put(a, s, why, route=''):
    c, m = cm(a); st[a] = [a, c, m, route or tri.get(a, {}).get('route', '') or '(c)', s, why]
for b in ('b1', 'b2'):
    for r in csv.DictReader(open(A + 'batches/%s/RESULTS.tsv' % b), delimiter='\t'):
        put(r['address'], 'done' if r['verdict'] == 'ACCEPT' else 'skipped-hold', '%s %s (batches/%s/RESULTS.tsv)' % (b, r['verdict'], b))
lay = {}
for l in open(A + 'work/bcheck/layout.log'):
    f = l.split()
    if len(f) > 1: lay[f[0]] = l.strip()
for l in open(A + 'work/bcheck/LAYOUT.tsv'):
    f = l.rstrip('\n').split('\t')
    if len(f) > 4: lay[f[0]] = '%s %s %s sizeof %s -> %s' % (f[0], f[1], f[2], f[3], f[4])
emp = {}
if os.path.exists(A + 'work/bcheck/RESULT.tsv'):
    for r in csv.DictReader(open(A + 'work/bcheck/RESULT.tsv'), delimiter='\t'): emp[r['address']] = r['verdict']
for l in open(A + 'work/c_rows_state.txt'):
    f = l.split(); a = f[0]
    if a in st: continue
    if 't3' in f: put(a, 'skipped-port', 'R486-1 (c) row: T3_PORT_QUEUE mentions it (stay-off)', '(c)'); continue
    d = lay.get(a, '')
    if 'DIFF' in d:
        sz = re.search(r'sizeof (\S+) -> (\S+)', d)
        if sz and sz.group(1) == '1':
            put(a, 'skipped-hold', 'R486-1 (c) row: R484-1 layout condition fails literally: an EMPTY local model gains only the vfptr (sizeof 1 -> %s); VC7.1 census %s; ruling R488-1' % (sz.group(2), emp.get(a, 'not run')), '(c)')
        else:
            put(a, 'skipped-hold', 'R486-1 (c) row: R484-1 layout condition fails: %s (a stand-in base / model without a vfptr: `virtual` shifts every field by 4); ruling R488-2' % d.split(' ', 2)[-1], '(c)')
G = {'gbd': 'step 2 BASEDROP generator (CHAIN_BASE_REDEF, B-nobase)', 'gsr': 'step 3 stand-in-member respell pilot (STUBRENAME)'}
for i in range(1, 8): G['gdb%d' % i] = 'step 2 re-spec on the DIRECT (RTTI primary) base header, landed define set %d' % i
best = {}
for g, txt in G.items():
    p = A + 'work/port_%s.tsv' % g
    if not os.path.exists(p): continue
    for l in open(p):
        f = l.rstrip('\n').split('\t')
        if len(f) < 3 or f[0] in st: continue
        best.setdefault(f[0], []).append('%s: %s %s' % (txt, f[1], re.sub(r'/tmp/\S+/', '', f[2])[:220] + (' (GEN_CRASH cause: the spec\'s define-set key maps to an EMPTY block in blocks.json, no landed includer text; NF486 scan2 re-ran these rows on landed sets and they fail on stand-in row code)' if 'list index out of range' in f[2] else '')))
for a, v in best.items(): put(a, 'skipped-hold', ' || '.join(v[:2]) + (' (+%d more define sets, same blocker)' % (len(v) - 2) if len(v) > 2 else ''))
for a in ('00911f80', '0093d030'):
    if a not in st: put(a, 'skipped-hold', 'step 2: scanned on an indirect base header (re-parent, R484-5); the direct base CAIStateGroup_FlyingThingBase.h has no landed includer define set (blocks.json): a header / opt-in change')
with open(A + 'STATUS.tsv', 'w') as o:
    o.write('address\tclass\tmethod\troute\tstatus\treason\n' + ''.join('\t'.join(v) + '\n' for k, v in sorted(st.items())))
sub = {'00581ae1': 'B-nobase local base callee decl', '00587749': 'B-nobase local base callee decl', '0072e7f0': 'B-nobase local base callee decl',
       '007b2a90': 'B-nobase local base callee decl', '00a5b0a0': 'B-nobase local base callee decl', '00a5b260': 'B-nobase local base callee decl',
       '00bc5970': 'B-nobase local base callee decl', '00852fd0': 'derived class defined by the header chain (own-class header, R483-2)'}
for a in ('005ee418', '006ad580', '00726920', '00750780', '00911f80', '0093d030'): sub[a] = 'scanned on an indirect base header (spec error, R484-5)'
rows = list(csv.DictReader(open(A + 'work/gen_split.tsv'), delimiter='\t'))
with open(A + 'TRIAGE_GEN_SPLIT.tsv', 'w') as o:
    o.write('address\tclass\tmethod\troute\tgen_cause\tsub_cause\tother_blocker_classes\tnf490_outcome\n')
    for r in rows:
        a = r['address']; c, m = cm(a) if a in pool else ('', '')
        cause = 'RENAME_NO_FIELD' if r['cause'] == 'UNSPLIT' and 'RENAME:' in r['needs'] else r['cause']
        out = st[a][4] + ': ' + st[a][5][:200] if a in st else 'not re-run (cause needs a ruling or a header / class port)'
        o.write('\t'.join([a, c, m, tri.get(a, {}).get('route', ''), cause, sub.get(a, ''), r['other_classes'], out]) + '\n')
print('STATUS', len(st), {k: sum(1 for v in st.values() if v[4] == k) for k in ('done', 'skipped-hold', 'skipped-port')}, 'TRIAGE', len(rows))
