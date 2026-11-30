#!/usr/bin/env python3
"""status485.py <agent folder>: STATUS.tsv for every line NF489 touched: NF481's 176 residue-next lines (gen15 verdict, or the batch
RESULTS verdict when batched), the q2 rows, the R481-3 lines (abicut485 verdict) and the R481-7 destructor lines (dtorid485 verdict)."""
import sys, csv, os, glob, re
A = sys.argv[1]
st = list(csv.reader(open(A + '/input/STATUS.tsv'), delimiter='\t'))[1:]
res = {}
for l in list(csv.reader(open(A + '/work/gen15/RESIDUE.tsv'), delimiter='\t'))[1:]: res[(l[2], l[1][:150])] = l[3]
pre = {}
for l in open(A + '/work/pre15.log'):
    m = re.match(r'^FAIL \S*/gen15/rows/([0-9a-f]{8})\.cpp (.*)$', l.strip())
    if m: pre[m.group(1)] = re.sub(r'^\S+:\d+:\d+: ', '', m.group(2))[:160]
ren = {}; verdict = {}
for b in sorted(glob.glob(A + '/batches/*/')):
    bn = os.path.basename(b.rstrip('/'))
    for f in ('renames.tsv',):
        if os.path.exists(b + f):
            for l in csv.reader(open(b + f), delimiter='\t'): ren[(l[0], l[1][:150])] = bn
    if os.path.exists(b + 'RESULTS.tsv'):
        for l in list(csv.reader(open(b + 'RESULTS.tsv'), delimiter='\t'))[1:]: verdict[(bn, l[0])] = (l[1], l[4] if len(l) > 4 else '')
ab = {(l[0], l[2][:150]): l[-1] for l in list(csv.reader(open(A + '/evidence/abicut485.tsv'), delimiter='\t'))[1:]}
dt = {(l[0], l[3]): l[10] for l in list(csv.reader(open(A + '/evidence/dtorid485.tsv'), delimiter='\t'))[1:]}
out = [('caller', 'target', 'caller_spelling', 'status', 'note')]
for c, t, sp, s481, note in st:
    k = (c, sp[:150])
    if k in ren:
        b = ren[k]; v = verdict.get((b, c), ('', ''))
        hold = b.endswith('_hold')
        if hold: v = verdict.get((b, c), ('', ''))
        out.append((c, t, sp, 'held' if hold else 'done', 'batch %s %s%s' % (b, 'HOLD: ' if hold else 'ACCEPT: ', v[1][:220] if hold else 'callee respelled; RESULTS.tsv')))
    elif s481 == 'residue-next':
        r = res.get(k, 'not reached by gen15')
        if c == '008c6b20' and t == '007fd3d0': r = 'generated, dropped from c1: SetValue(long) -> SetLifeTimeSeconds(float) adds an int-to-float conversion (DIFFER 442 v 439); the row lands done-partial'
        elif r.startswith('row: clang') is False and c in pre and k not in ren: r = 'generated, precheck FAIL: ' + pre[c]
        out.append((c, t, sp, 'residue-next', 'gen15: ' + r))
    elif s481 == 'skipped-ruling' and (c, t) in dt:
        out.append((c, t, sp, 'researched', 'R481-7 dtorid485: %s (RESEARCH.tsv; NAME_FIXES.tsv when MISLABEL); no edit' % dt[(c, t)][:120]))
    elif s481 == 'skipped-ruling' and k in ab:
        out.append((c, t, sp, 'researched', 'R481-3 abicut485: %s (RESEARCH.tsv); no edit' % ab[k]))
# hand-edited lines that were tried and pulled before gating (census TOO_MANY on the scope tokens That / Sub)
for i, x in enumerate(out):
    if x[0] in ('0079c640', '007c3e90') and x[3] == 'residue-next':
        out[i] = x[:3] + ('residue-next', 'NF489 hand respell to ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z prechecked (work/hand16), not gated: census of the old name is TOO_MANY (scope token That / Sub: 533 / 336 candidates); a long census run first')
for x in list(csv.reader(open(A + '/input/STATUS.tsv'), delimiter='\t'))[1:]:
    if x[0] == '006be080': out.append((x[0], x[1], x[2], 'researched', 'R481-11: 0x0041A3F0 is GetDVDMusicDir (RESEARCH.tsv); the landed caller 0x0042DED5 is the wrong one (NAME_FIXES.tsv); this row stays held until 0x0042DED5 is respelled'))
open(A + '/STATUS.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
import collections; print(collections.Counter(x[3] for x in out[1:]))
