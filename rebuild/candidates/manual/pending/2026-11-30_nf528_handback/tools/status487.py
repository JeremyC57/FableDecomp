#!/usr/bin/env python3
"""status487.py: STATUS.tsv for every line NF489 touched: the NF489 researched lines (R481-3 / R481-7 / R481-11), the 9 CInputProcess
lines, the two CBossDef / CHeroMorphDef self lines, the GPlayMusic caller line, and the 159 residue-next lines (TRIAGE.tsv), with batch
verdicts read from batches/<b>/RESULTS.tsv and batches/<b>_hold/RESULTS.tsv (renames.tsv maps a row's lines)."""
import csv, os, glob, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
verdict = {}
for f in glob.glob(W + '/batches/*/RESULTS.tsv'):
    b = os.path.basename(os.path.dirname(f))
    for l in list(csv.reader(open(f), delimiter='\t'))[1:]:
        if len(l) > 1: verdict[l[0]] = (b, l[1], (l[4] if len(l) > 4 else '')[:160])
lines = {}
for f in glob.glob(W + '/batches/*/renames.tsv'):
    b = os.path.basename(os.path.dirname(f))
    for r in csv.reader(open(f), delimiter='\t'):
        if r: lines[(r[0], r[1][:150])] = (b, r[2])
pulled = {}
if os.path.exists(W + '/batches/PULLED.tsv'):
    for r in csv.reader(open(W + '/batches/PULLED.tsv'), delimiter='\t'):
        if len(r) > 2: pulled[r[1]] = r[2][:200]
def batch_status(c, sp):
    k = (c, sp[:150])
    if k not in lines: return None
    b, P = lines[k]; v = verdict.get(c)
    if c in pulled and (not v or v[1] != 'ACCEPT'): return ('held', '%s: %s' % (b.replace('_hold', ''), pulled[c]))
    if not v: return ('held', '%s: not gated' % b)
    return ('done' if v[1] == 'ACCEPT' else 'held', '%s %s -> %s; %s' % (v[0], v[1], P[:90], v[2]))
out = [('caller', 'target', 'caller_spelling', 'status', 'note')]
st = list(csv.reader(open(W + '/input/STATUS.tsv'), delimiter='\t'))[1:]
res = {}
for l in list(csv.reader(open(W + '/work/s1res.tsv'), delimiter='\t')): res[(l[0], l[2][:60])] = l[4]
for c, t, sp, s, note in st:
    if s in ('done', 'held'): continue
    bs = batch_status(c, sp)
    if bs: out.append((c, t, sp, bs[0], bs[1])); continue
    if s == 'researched':
        if c in ('004e0d62', '004e422f'): out.append((c, t, sp, 'ruling-needed', 'R487-1: name fix confirmed (rtti-vtables, label_trust, NF489 dtorid485); the self flip route needs a ruling (CBossDef.h exists; CHeroMorphDef only in _quarantine)')); continue
        if c == '006be080': continue
        out.append((c, t, sp, 'residue', 'gen487: ' + res.get((c, sp[:60]), 'not regenerated')[:200])); continue
    tri = None
    for l in list(csv.reader(open(W + '/TRIAGE.tsv'), delimiter='\t'))[1:]:
        if l[0] == c and l[2][:150] == sp[:150]: tri = l; break
    if tri: out.append((c, t, sp, {'PORT': 'skipped-port', 'EXT': 'residue-ext', 'RESEARCH': 'researched', 'HELD': 'held', 'BATCH': 'held'}[tri[3]], tri[3] + ' ' + tri[4] + ': ' + tri[5][:200]))
for c in ('0048b3b0', '0048b400', '0048b440', '0048b4a0', '0048b500', '0048b540', '0048b580', '0048b660', '0048b6c0'):
    out.append((c, '00a0d3d0', '(stale table line, see NOTES)', 'ruling-needed', 'R487-2: no landed source declares the witness spelling (NF424 S1 header port); census TOO_MANY (dtor / destroy / Destroy tokens): table delete needs a tightened census rule, else R480-7 booked debt'))
for c, t, sp in (('0042ded5', '0041a3d0', '?GetDVDMusicDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ'), ('006be080', '0041a3f0', '?GetSoundDataDirectory@@YI?AVCWideString@@XZ')):
    bs = batch_status(c, sp) or ('held', 'd2 not gated')
    out.append((c, t, sp, bs[0], bs[1]))
for i, x in enumerate(out):
    if x[0] == '006e0fa0' and x[3] == 'residue': out[i] = x[:3] + ('skipped-held', 'gen487 M2F generated (work/g6), pulled from d3 before gating: NF486 has this row in its batches')
    if x[0] in ('00787c0c', '00456903') and x[1] in ('00787bf1', '00993fd0') and x[3] == 'residue': out[i] = x[:3] + ('researched', 'R481-3 UNKNOWN (NF489 abicut485): undecided by cleanup; not regenerated')
seen = set(); out = [x for x in out if not ((x[0], x[1], x[2]) in seen or seen.add((x[0], x[1], x[2])))]
open(W + '/STATUS.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
print(collections.Counter(x[3] for x in out[1:]))
