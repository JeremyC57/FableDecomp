#!/usr/bin/env python3
"""triage481.py: TRIAGE.tsv and STATUS.tsv for every ENTRIES line (one line per caller row x wrong spelling).
TRIAGE: caller kind target caller_spelling pdb_spelling bucket reason, where bucket is
  generated (gen481 wrote a respell) / residue:<family> (gen481's reason, families below) / prefail (generated, clang precheck failed) /
  screened (generated, dropped by a screen: reserved target, identity doubt, test precheck needs cl /Zs).
STATUS: one line per ENTRIES line: caller target caller_spelling status note, status in
  done (in an ACCEPT batch) / held (gated, HOLD with reason) / skipped-port / skipped-ruling / skipped-held / residue-next (a generator
  extension or a precheck fix is the next step) / not-reached.
Families of residue reasons (FAMILY below) decide the status."""
import os, re, csv, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
E = list(csv.reader(open(A + '/ENTRIES.tsv'), delimiter='\t'))[1:]
full = {(l[0], l[3][:160]): l for l in list(csv.reader(open(A + '/work/classified.tsv'), delimiter='\t'))[1:]}
G = os.environ.get('TRIAGE_GEN', A + '/work/gen14')   # round 2: the latest generator run (gen14); the batches are checked FIRST
plan = {(p[0], p[2]): p for p in list(csv.reader(open(G + '/PLAN.tsv'), delimiter='\t'))[1:]}
res = {(r[2], r[1]): r[3] for r in list(csv.reader(open(G + '/RESIDUE.tsv'), delimiter='\t'))[1:]}
pref = {}
for f in (A + '/work/gen2_prefail.tsv', A + '/work/pre9.log', A + '/work/pre10.log'):
    for l in open(f):
        x = l.rstrip('\n').split(' ', 2) if f.endswith('.log') else l.rstrip('\n').split('\t')
        if f.endswith('.log'):
            if x[0] != 'FAIL': continue
            x = [os.path.basename(x[1])[:8], 'FAIL', x[2] if len(x) > 2 else '']
        pref[x[0]] = x
port = {l.split('\t')[0] for l in open(A + '/work/b2_classport.tsv') if l.strip()}
drop = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1] for f in (A + '/work/cand1_drop.tsv', A + '/evidence/screen_drops.tsv') for l in open(f) if l.strip()}
LANDED = {'b4'}   # landed by the coordinator before round 2
acc, held, line = {}, {}, {}
for d in glob.glob(A + '/batches/*/RESULTS.tsv'):
    b = os.path.basename(os.path.dirname(d))
    if b.startswith('ungated'): continue
    for r in list(csv.reader(open(d), delimiter='\t'))[1:]:
        if r[1] == 'ACCEPT': acc[r[0]] = b
        elif r[1] == 'HOLD': held[r[0]] = (b.replace('_hold', ''), r[4])
for f in glob.glob(A + '/batches/b*/renames.tsv'):
    b = os.path.basename(os.path.dirname(f))
    for x in csv.reader(open(f), delimiter='\t'):
        if x: line[(x[0], x[1])] = (b.replace('_hold', ''), x[2])
inbatch = {}
for f in glob.glob(A + '/batches/b*/rows.txt'):
    b = os.path.basename(os.path.dirname(f)).replace('_hold', '')
    for a in open(f).read().split(): inbatch[a] = b
FAMILY = [  # (regex on the reason, family, status)
    (r'vftable', 'vftable', 'skipped-port'),
    (r'special member', 'special_member', 'skipped-port'),
    (r'template|std scope', 'template_scope', 'skipped-port'),
    (r'modelled in the row|included header that lacks|declared in the row text|nested', 'model_or_header', 'skipped-port'),
    (r'NF281 D1', 'friend_standin', 'skipped-port'),
    (r'unproven self name', 'identity_or_abi', 'skipped-ruling'),
    (r'class template instance', 'template_scope', 'skipped-port'),
    (r'protected|private', 'access_friend', 'residue-next'),
    (r'R481-1: class-typed', 'class_port', 'skipped-port'),
    (r'virtual PDB member on the row', 'model_or_header', 'skipped-port'),
    (r'destructor identity', 'identity_or_abi', 'skipped-ruling'),
    (r'source changed since', 'stale_locator', 'residue-next'),
    (r'calling convention|free stand-in for a member|member stand-in for a free|parameter count|data stand-in|function stand-in', 'identity_or_abi', 'skipped-ruling'),
    (r'clang errors at HEAD', 'head_parse', 'residue-next'),
    (r'callee text|member call|non-call reference|macro|not located|not in the row file|body|plain statement|shares its line|overlapping|line 1|no header', 'callsite_shape', 'residue-next'),
    (r'enum .* unknown|type|return', 'types', 'residue-next'),
    (r'not demangled|not parsed', 'parse', 'residue-next'),
]
def fam(why):
    for rx, f, st in FAMILY:
        if re.search(rx, why): return f, st
    return 'other', 'residue-next'
tri, sta = [], []
for c, k, t, cs, ps, src in E:
    l = full.get((c, cs)); csf = l[6] if l else cs
    if (c, csf) in line:   # batch first: a line in a gated batch's renames
        b, new = line[(c, csf)]; bucket, why = 'generated', 'gen481 respell to %s' % new
        if c in acc: st, note = 'done', ('batch %s, landed by the coordinator' % b) if b in LANDED else 'batch %s ACCEPT (handed back)' % b
        elif c in held: st, note = 'held', 'gated in %s: %s' % held[c]
        else: st, note = 'not-reached', 'batch %s, prechecked and locked, gates not finished this round' % b
    elif c in port and c not in inbatch:
        bucket, why, st, note = 'residue:class_port', 'R481-1 pointer to a class used through members: precheck fails on the incomplete PDB class', 'skipped-port', 'listed for the NF482 class-port route (work/b2_classport.tsv)'
    elif (c, csf) in plan:
        if c in acc: bucket, why, st, note = 'generated', 'gen481 %s' % plan[(c, csf)][1], 'done', 'batch ' + acc[c]
        elif c in held: bucket, why, st, note = 'generated', 'gen481 %s' % plan[(c, csf)][1], 'held', 'gated in %s: %s' % held[c]
        elif c in pref: bucket, why, st, note = 'prefail', 'clang precheck %s: %s' % (pref[c][1], pref[c][2] if len(pref[c]) > 2 else ''), 'residue-next', 'generated text needs a fix (precheck)'
        elif c in drop: bucket, why, st, note = 'screened', drop[c], 'skipped-held', drop[c]
        else:
            bucket, why, st = 'generated', 'gen481 %s' % plan[(c, csf)][1], 'not-reached'
            note = 'generated, not batched (target shared with a batch / reserved / locked elsewhere: next round)'
    else:
        why = res.get((c, csf), 'not examined (row not located)')
        f, st = fam(why); bucket = 'residue:' + f; note = why
    tri.append((c, k, t, cs, ps, bucket, why))
    sta.append((c, t, cs, st, note))
open(A + '/TRIAGE.tsv', 'w').write('caller\tkind\ttarget\tcaller_spelling\tpdb_spelling\tbucket\treason\n' + ''.join('\t'.join(x) + '\n' for x in tri))
open(A + '/STATUS.tsv', 'w').write('caller\ttarget\tcaller_spelling\tstatus\tnote\n' + ''.join('\t'.join(x) + '\n' for x in sta))
print('TRIAGE', collections.Counter(x[5] for x in tri).most_common())
print('STATUS', collections.Counter(x[3] for x in sta).most_common())
