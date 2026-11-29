#!/usr/bin/env python3
"""status484.py: STATUS.tsv for every pool row NF484 touched (B-nobase direct / via, the header-chain rows, the (b) rows), from
work/port_gnc.tsv (B-nobase, no rename / chain), work/port_gnr.tsv (rest with RENAME=1 CHAIN=1), work/port_gch.tsv (chain rows),
work/bcheck/RESULT.tsv and the batches' RESULTS.tsv. Columns: address, class, method, route, status, reason."""
import csv, re, os, glob
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tri = {r['address']: r for r in csv.DictReader(open(A + '/input/TRIAGE.tsv'), delimiter='\t')}
def port(f):
    d = {}
    if os.path.exists(A + '/work/' + f):
        for l in open(A + '/work/' + f):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3: d[q[0]] = (q[1], re.sub(r'/tmp/\S+?/(?=[^/\s]+\.cpp)|/home/user/FableDecomp/rebuild/', '', q[2]))
    return d
gnc, gnr, gch, gph = port('port_gnc.tsv'), port('port_gnr.tsv'), port('port_gch.tsv'), port('port_gph.tsv')
gch.update(port('port_gch2.tsv'))
acc = {}
for f in glob.glob(A + '/batches/*/RESULTS.tsv'):
    b = f.split('/')[-2]
    for r in csv.DictReader(open(f), delimiter='\t'): acc[r['address']] = (b, r['verdict'], r['reason'])
bc = {r['address']: r for r in csv.DictReader(open(A + '/work/bcheck/RESULT.tsv'), delimiter='\t')} if os.path.exists(A + '/work/bcheck/RESULT.tsv') else {}
def classify(v, d):
    if v == 'EMPTY_MODEL_OK': return 'skipped-ruling', 'R484-2 EMPTY_MODEL: HEAD local model is an empty class (sizeof 1); the port gives sizeof(base); every other R483-1 check passes (%s)' % d[:300]
    if v == 'LAYOUT_OK' and 'unused-pad-straddle-split' in d: return 'skipped-ruling', 'R484-3 PAD_SPLIT: an unused pad array straddles sizeof(base) (dropped, the generator re-pads to the first kept field); layout equal otherwise (%s)' % d[:300]
    if v == 'LAYOUT_OK': return 'ready', d[:300]
    if v == 'R483_FAIL' and re.search(r'FAIL vftable entries \d+ != base', d): return 'skipped-ruling', 'R484-4 PLACEHOLDER_VIRTUALS: the local model gives itself its vfptr with stand-in `virtual vNN()` slots; deriving adds them as new slots (R482-1 bars non-overrides) (%s)' % d[:300]
    if v == 'R483_FAIL': return 'skipped-hold', 'R483-1 check failed: %s' % d[:300]
    if 'redefinition' in d or 'CHAIN' in d: return 'skipped-hold', 'header-chain collision not resolvable by dropping the local duplicate: %s' % d[:300]
    if 'private member' in d or 'protected member' in d: return 'skipped-hold', 'the row code uses a base member the header makes inaccessible (access is a header change): %s' % d[:300]
    if 'incomplete type' in d or 'unknown type name' in d or 'no member named' in d or 'undeclared identifier' in d or 'cannot initialize' in d or 'member reference base type' in d:
        return 'skipped-hold', 'the row code reaches the base bytes through its own stand-in types (a typed member the header declares as another type / name); no non-cast spelling under the header: %s' % d[:300]
    if v == 'LAYOUT_FAIL' and 'size ' in d: return 'skipped-hold', 'layout not equal (sizeof changes under the base alignment): %s' % d[:300]
    return 'skipped-hold', '%s: %s' % (v, d[:300])
out = [['address', 'class', 'method', 'route', 'status', 'reason']]
seen = set()
def add(a, route, st, why):
    if a in seen: return
    seen.add(a); t = tri.get(a, {}); out.append([a, t.get('class', ''), t.get('method', ''), route, st, why.replace('\t', ' ')])
for a, (b, v, r) in sorted(acc.items()):
    if v == 'ACCEPT': add(a, 'B-nobase' if 'B-nobase' in r else 'B-stub', 'done', '%s ACCEPT (%s)' % (b, 'batches/%s/RESULTS.tsv' % b))
    elif 'pending R484' in r: add(a, 'B-nobase', 'skipped-ruling', '%s gated, HOLD pending %s' % (b, r[:400]))
    else: add(a, 'B-nobase', 'skipped-hold', '%s HOLD: %s' % (b, r[:300]))
for src, route in ((gch, 'chain'), (gph, 'B-nobase PLACEHOLDER=1'), (gnc, 'B-nobase'), (gnr, 'B-nobase')):
    for a, (v, d) in sorted(src.items()):
        st, why = classify(v, d)
        if src is gph and v in ('GEN_FAIL', 'R483_FAIL'): st, why = 'skipped-hold', 'R484-4 placeholder variant not applicable (the placeholder is named elsewhere in the row, or the model declares real new virtuals): ' + d[:200]
        if a == '00a4e150': st, why = 'skipped-hold', 'step 2: layout-equal after dropping the local C3DVector for the chain\'s, but objgate NOT_EQ (the header C3DVector\'s inline operator* / += differ in signature and body; evidence/step2_chain/objgate_00a4e150.txt)'
        add(a, route + (' (RENAME=1 CHAIN=1)' if src in (gnr, gch) else ''), st, why)
for l in open(A + '/work/nobase_direct_skipped.tsv'):
    a, why = l.rstrip('\n').split('\t'); add(a, 'B-nobase', 'skipped-held', why)
for r in csv.DictReader(open(A + '/input/TRIAGE.tsv'), delimiter='\t'):
    a = r['address']
    if r['route'] == 'B-nobase' and r['class_ab'] == 'a' and r['bases'].split(';')[0] != r['declaring'].split('|')[0]:
        add(a, 'B-nobase via ' + r['bases'].split(';')[0], 'skipped-ruling', 'R484-5 VIA: the retail direct base is %s, not the declaring %s; deriving from the declaring header re-parents the class (the NF483 b2 0x00725E60 precedent)' % (r['bases'].split(';')[0], r['declaring'].split('|')[0]))
for a, r in sorted(bc.items()):
    add(a, '(b) no engine header', 'skipped-ruling', 'R484-1 (b) census: `virtual` on the self declaration in the row\'s own derived model: %s, self %s, no ??_7 / ??_G / ??_E COMDAT added or changed; R482-2 slot condition cannot be met against the stand-in base (placeholder slot list)' % (r['verdict'], r['self_def']))
open(A + '/STATUS.tsv', 'w').write('\n'.join('\t'.join(x) for x in out) + '\n')
import collections; print(collections.Counter(x[4] for x in out[1:]))
