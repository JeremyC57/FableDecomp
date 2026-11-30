#!/usr/bin/env python3
"""status491.py: STATUS.tsv for every entry NF491 touched (address, family, old self, new self, status, note):
  - batches/<b>/RESULTS.tsv ACCEPT -> done (<b>); batches/<b>_hold/RESULTS.tsv HOLD -> held (<b>_hold: reason);
  - generator declines (work/<gen>/RESIDUE.tsv of the spec runs that fed the batches) -> held-generator (reason);
  - mkspec491 HOLD units of the waves (work/<wave>_units.tsv) whose self is not in a batch -> held-unit (reason);
  - the R489-4 lines and EXT lines from input/TRIAGE.tsv -> not-reached.
Later sources never overwrite an earlier status for the same address. Writes STATUS.tsv in the agent folder."""
import os, csv, glob, re
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
st = {}
def put(a, fam, old, new, s, note):
    if a not in st: st[a] = (fam, old, new, s, note.replace('\t', ' ').replace('\n', ' ')[:400])
fam = {'b1': 'ptr2ref', 'b2': 'ptr2ref / ptr2cref', 'b3': 'cv / integer', 'c1': 'class pilot'}
for d, s, b in [(b, 'done', b) for b in ('b1', 'b2', 'b3', 'c1')] + [(b + '_hold', 'held', b) for b in ('b1', 'b2', 'b3', 'c1')]:
    if True:
        p = '%s/batches/%s/RESULTS.tsv' % (W, d)
        if not os.path.exists(p): continue
        for r in csv.DictReader(open(p), delimiter='\t'):
            put(r['address'], fam[b], r['old'], r['new'], s, '%s: %s' % (d, r['reason'] if s == 'held' else 'ACCEPT (finalize491)'))
for g, f in (('g_w1a2', 'ptr2ref / ptr2cref'), ('g_b2c', 'ptr2ref'), ('g_w1b2', 'ptr2ref'), ('g_w3a', 'cv / integer'), ('g_c1', 'class pilot'), ('g_w4so', 'class pilot')):
    p = '%s/work/%s/RESIDUE.tsv' % (W, g)
    if os.path.exists(p):
        for r in csv.DictReader(open(p), delimiter='\t'): put(r['address'], f, '', '', 'held-generator', 'sr491: ' + r['reason'])
put('00af4530', 'class pilot', '?AddComponent@CParticleSystem@NParticleEngine@@QAEAAVCPSCBase@2@ABVCCharString@2@ABK_N2@Z', '', 'held',
    'class pilot: NParticleEngine::CCharString -> ::CCharString cannot be spelled without renaming the row\'s own stand-in namespace class, which its callee CreateComponent also takes (row code typed for the stand-in)')
for lg, f in (('pre_g_w1a2.log', 'ptr2cref'), ('pre_g_w1b2.log', 'ptr2ref'), ('pre_g_w4so.log', 'class pilot')):
    p = '%s/work/%s' % (W, lg)
    if os.path.exists(p):
        for l in open(p):
            if l.startswith(('FAIL', 'TOOLCHAIN')):
                a = os.path.basename(l.split()[1])[:8]
                put(a, f, '', '', 'held', 'generated row fails clang (row code writes through / passes the parameter as non-const, or a generator gap): ' + ' '.join(l.split()[2:])[:300])
for u, f in (('w1b2_units.tsv', 'ptr2ref'), ('w3a_units.tsv', 'cv / integer')):
    p = '%s/work/%s' % (W, u)
    if os.path.exists(p):
        for r in csv.DictReader(open(p), delimiter='\t'):
            if r['verdict'] == 'HOLD': put(r['unit'], f, '', '', 'held-unit', 'mkspec491: ' + r['reason'])
p = W + '/input/TRIAGE.tsv'
if os.path.exists(p):
    for r in csv.DictReader(open(p), delimiter='\t'):
        if r.get('class') == 'EXT' or 'EXT' in (r.get('family') or ''):
            put(r['caller'], 'EXT / R489-4', r.get('caller_spelling', ''), '', 'not-reached', 'NF491 did not reach the EXT / R489-4 lines (task 4 / 5): ' + (r.get('reason') or '')[:200])
with open(W + '/STATUS.tsv', 'w') as o:
    o.write('address\tfamily\told_self\tnew_self\tstatus\tnote\n')
    for a in sorted(st): o.write('%s\t%s\n' % (a, '\t'.join(st[a])))
import collections; print(collections.Counter(v[3] for v in st.values()))
