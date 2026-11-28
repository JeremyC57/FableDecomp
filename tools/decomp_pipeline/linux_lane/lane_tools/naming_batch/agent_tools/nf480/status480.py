#!/usr/bin/env python3
"""status480.py [batch...]: STATUS.tsv for every ENTRIES line (caller, kind, target, status, detail) from TRIAGE.tsv, work/shape.tsv,
work/pruned.tsv and the batches' RESULTS.tsv / renames.tsv. Status vocabulary (standing brief): done / held (in a batch, HOLD) /
skipped-port / skipped-held / skipped-research / rejected / done-equivalent / residue."""
import sys, os, csv, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tri = list(csv.DictReader(open(A + '/TRIAGE.tsv'), delimiter='\t'))
shape = {}
for l in open(A + '/work/shape.tsv'):
    q = l.rstrip('\n').split('\t'); shape[(q[0], q[1])] = q[3]
pr = {}
for l in open(A + '/work/pruned.tsv') if os.path.exists(A + '/work/pruned.tsv') else []:
    q = l.rstrip('\n').split('\t'); pr[q[1]] = q[2]
inb = {}
for b in sys.argv[1:]:
    B = A + '/batches/' + b; res = {r['address']: r for r in csv.DictReader(open(B + '/RESULTS.tsv'), delimiter='\t')}
    for l in open(B + '/renames.tsv'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 3: inb[(q[0], q[1], q[3])] = (b, res.get(q[0], {}).get('verdict', '?'), res.get(q[0], {}).get('reason', '')[:200])
out = []
for r in tri:
    a, t, s, o, why = r['caller'], r['target'], r['wrong'], r['outcome'], r['reason']
    sh = shape.get((a, t), '')
    if (a, s, t) in inb:
        b, v, rs = inb[(a, s, t)]
        st, d = ('done', 'batch %s ACCEPT' % b) if v == 'ACCEPT' else ('held', 'batch %s HOLD: %s' % (b, rs))
    elif o == 'generated' and a in pr: st, d = 'skipped-port', pr[a]
    elif sh == 'vftable': st, d = 'skipped-port', 'emitted ??_7 vftable spelling (local base-class names): a class-model port, NF308 Q2; vtable change = hand-back decision'
    elif why.startswith('done-equivalent'): st, d = 'done-equivalent', why
    elif why.startswith('name: PDB spelling in neither') or sh in ('data', 'data_or_c', 'unparsed'): st, d = 'residue', 'data symbol: the generator has no data route (' + why + ') [shape %s]' % sh
    elif why.startswith('target: in a pending RESERVED'): st, d = 'skipped-held', why + ' (Codex reserved target; RULINGS_NEEDED)'
    elif why.startswith('row:') or why.startswith('target:'): st, d = 'skipped-held', why
    elif why.startswith('retype changes the code'): st, d = 'rejected', why + ' (brief: a retype that changes the code is residue / T3)'
    elif why.startswith('name:'): st, d = 'skipped-research', why
    elif o in ('ast_error', 'unresolved'): st, d = 'residue', why
    elif o == 'unlocated': st, d = 'residue', 'not located: libclang finds no main-file reference to the wrong spelling; cause not examined [shape %s]' % sh
    elif why.startswith('class ') and 'defined in the row more than once / in another scope' in why: st, d = 'residue', 're-scope not attempted (scope438 / NF300 Q2 not run): ' + why + ' [shape %s]' % sh
    elif why.startswith(('special member', 'template scope', 'class ', 'virtual PDB', 'stand-in has a body', 'model ', 'outer scope', 'type:', 'static v', 'non-call')):
        st, d = 'skipped-port', why + (' [shape %s]' % sh)
    else: st, d = 'residue', why + (' [shape %s]' % sh)
    out.append((a, r['kind'], t, st, d.replace('\t', ' ')))
open(A + '/STATUS.tsv', 'w').write('caller\tkind\ttarget\tstatus\tdetail\n' + ''.join('\t'.join(x) + '\n' for x in out))
c = collections.Counter(x[3] for x in out); print(dict(c))
