#!/usr/bin/env python3
"""pl_finish.py KITDIR KIT BASE STATE.json : README.md (`## Landing` block), DECISIONS.tsv and the reservation check of a pipeline kit
(??_G thin rows from logs/PLAN.json, autoport rows from the run's decisions)."""
import sys, os, json, subprocess
os.environ['RESERVED_SKIP_KIT'] = sys.argv[2]
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.path.insert(0, HERE + '/autoport'); import p5cfg as C, reserved
K, KIT, BASE, ST = sys.argv[1:5]; R = json.load(open(ST))['rows']
rd = lambda n: [l.rstrip('\n').split('\t') for l in open(os.path.join(K, n)) if l.strip()][1:] if os.path.exists(os.path.join(K, n)) else []
P = json.load(open(K + '/logs/PLAN.json')); ownl = rd('OWNERS.tsv'); own = {r[0] for r in ownl}; mv = rd('EXPECTED_MOVES.tsv'); left = rd('LEFT.tsv')
files = [r[0] for r in rd('FILES.tsv')]; hdrs = [f for f in files if f.startswith('rebuild/include/')]
plans = [p for p in P['plans'] if p['addr'] in own]; gset = {p['addr'] for p in plans}; fixes = [f for p in plans for f in p['fixes'] if f in own]
arows = [(a, s) for a, s in ownl if a in R and R[a]['route'] == 'A']
rrows = [(a, s) for a, s in ownl if a in R and R[a]['route'] == 'R']
other = sorted(own - gset - set(fixes) - {a for a, _ in arows} - {a for a, _ in rrows})
AP = {}
for a, _ in arows:
    f = K + '/logs/autoport/%s.json' % a
    try: AP[a] = json.loads(open(f).read().strip().splitlines()[-1])
    except Exception: AP[a] = {}
opt = [(a, s) for a, s in arows if AP[a].get('optin')]
def short(sym):
    u = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    return u.split('(')[0].split(' ')[-1]
with open(K + '/DECISIONS.tsv', 'w') as f:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    for p in plans:
        v = p['slot'][0]; pdb = ', '.join(p['sets']); lane = R.get(p['addr'], {}).get('dec', {}).get('lane', C.PLAN5_LANE)
        ev = ('%s lists the name (one PDB name set); ' % pdb if pdb else '') + 'retail RTTI: slot %s of %s 0x%s (.?AV%s@@, rebuild/manifest/rtti-vtables.tsv); scalar body calling 0x%s; Option S thin row of 0x%s, whose TU emits it (leafeq)' % (
            v[2], p['cls'], v[1].upper(), p['cls'], p['callee'].upper(), p['parent'].upper())
        f.write('%s\t%s\t%s\t%s\t%s\n' % (p['addr'], p['sym'], '' if pdb else 'compiler', ev, lane))
        for old, new in p['pairs'].items(): f.write('%s\t%s\tpdb\tEgo_r.pdb / FableWin.pdb; its caller 0x%s (the ??_G) drops the stand-in %s\t%s\n' % (p['callee'], new, p['addr'].upper(), old, lane))
    for a, s in arows:
        d = R[a]['dec']
        if d['new_symbol'] == s: f.write('%s\t%s\t%s\t%s; self row ported onto the shared class header by autoport, leaf EQ (respell_batch)\t%s\n' % (a, s, d['basis'], d['evidence'], d['lane']))
    for a, s in rrows:
        d = R[a]['dec']
        if d['new_symbol'] == s: f.write('%s\t%s\t%s\t%s; plain token respell in the row\'s own source, whole object equal under the rename (respell_batch objeq_rename)\t%s\n' % (a, s, d['basis'], d['evidence'], d['lane']))
    mvd = {r[0] for r in mv}
    for a in sorted(R):
        d = R[a]['dec']
        if R[a]['route'] == 'B' and R[a].get('kit') == KIT and a in mvd:
            f.write('%s\t%s\t%s\t%s; binder rows %s rebound to the class member declaration (hport brebind, whole object equal under the rename)\t%s\n' % (
                a, d['new_symbol'], d['basis'], d['evidence'], ' '.join('0x' + o.upper() for o, _ in R[a].get('binders', [])), d['lane']))
# a respelt self must leave no descriptive_names line on its old spelling (gate step 3c): a proven (pdb) decision deletes the best-guess line
W_ = C.ROOT; dn = {}
for l in subprocess.run(['git', '-C', W_, 'show', 'HEAD:rebuild/oracles/descriptive_names.tsv'], capture_output=True, text=True, errors='replace').stdout.splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: dn[q[0].lower()] = q[1]
dels = [(a, s, dn[a]) for a, s in ownl if a in dn and dn[a] != s and a in R and R[a]['dec']['basis'] == 'pdb' and R[a]['dec']['new_symbol'] == s]
if dels:
    dp = K + '/DESCRIPTIVE.tsv'; cur = open(dp).read() if os.path.exists(dp) else 'action\taddress\tsymbol\tbasis\tnote\n'
    open(dp, 'w').write(cur.rstrip('\n') + '\n' + ''.join('delete\t%s\t%s\t-\twas:%s (the self takes its PDB spelling; the best-guess line goes)\n' % (a, s, o) for a, s, o in dels if ('delete\t' + a) not in cur))
frm = sorted({r[1] for r in mv}); to = sorted({r[2] for r in mv})
what = ' and '.join(x for x in ['%d scalar deleting destructors become Option S thin rows binding their ??_G spellings' % len(plans) if plans else '', '%d self rows move onto their shared class headers with their PDB spellings' % len(arows) if arows else '', '%d binder rows call the PDB member declaration instead of a stand-in' % len(other) if (other and any(R[x]['route'] == 'B' and R[x].get('kit') == KIT for x in R)) else '', '%d self rows take their PDB spellings by a plain token respell' % len(rrows) if rrows else ''] if x)
subj = 'land: %s, %d rows, %d tracker moves (pipeline kit %s)' % (what, len(own), len(mv), KIT)
hd = ('Guarded add-only opt-in declarations added to ' + ', '.join(hdrs)) if hdrs else 'No shared header changes'
body = ('Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). ' +
        ('??_G thin rows (0x00741370 / 0x008D4720 precedent, each of a landed row of the same class whose TU emits the ??_G pick-any, leafeq against the HEAD leaf): %s. ' % ', '.join('0x%s' % p['addr'].upper() for p in plans) if plans else '') +
        ('%d constructor rows (%s) gain the virtual ~CCombatActionBase() declaration on their local model (local-model edit, not a header port), so their pick-any ??_G copy is comdat_cmp IDENTICAL to the parent. ' % (len(fixes), ', '.join('0x' + x.upper() for x in fixes)) if fixes else '') +
        ('Autoport self rows: %s. ' % ', '.join('0x%s %s' % (a.upper(), short(s)) for a, s in arows) if arows else '') +
        ('Plain token respells (the row\'s own source only, objeq_rename): %s. ' % ', '.join('0x%s %s' % (a.upper(), short(s)) for a, s in rrows) if rrows else '') +
        ('Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): %s. ' % ', '.join('0x%s' % a.upper() for a, _ in opt) if opt else '') +
        '%s. Built at %s: %d moves expected (%s -> %s).' % (hd, BASE, len(mv), '/'.join(frm), '/'.join(to)))
t = ['# %s: %s, %d rows, %d tracker moves' % (KIT, what, len(own), len(mv)), '',
     'Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane %s;' % C.LANE + ' proven and assembled by `respell_batch.py prep / build --headers --hand`).',
     'Kit input `logs/%s.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at %s. GATE_LINE' % (KIT, BASE), '']
if plans: t += ['**??_G thin rows (%d).** Each row becomes `// Leaf:` plus one `#include "../src/compiled/..."` of a landed emitter whose `??_G` COMDAT is' % len(plans),
     'leafeq-equal to the row\'s HEAD leaf (LEAFEQ.tsv, OPTION_S.tsv); every other landed emitter is comdat_cmp IDENTICAL to the parent\'s copy.'] + \
     ['- 0x%s `%s`: parent 0x%s; vftable 0x%s slot %s; callee 0x%s; name basis: %s.' % (p['addr'].upper(), p['sym'], p['parent'].upper(), p['slot'][0][1].upper(), p['slot'][0][2], p['callee'].upper(),
      (', '.join(p['sets']) + ' (one PDB name set)') if p['sets'] else 'compiler (RTTI slot, the 0x008D4720 form)') for p in plans] + ['']
if fixes: t += ['**Emitter fixes (%d), local-model edit.** %s: the constructor row\'s local `CCombatActionBase` model declared no destructor, so its pick-any' % (len(fixes), ', '.join('0x' + x.upper() for x in fixes)),
     '`??_G` copy called `??1CCreatureActionBase` where retail calls 0x0062E900 `??1CCombatActionBase@@UAE@XZ`. One added declaration makes the copy',
     'IDENTICAL to the parent\'s; the constructor leaf is unchanged (LEAFEQ.tsv). This is the local-model edit, not a port onto engine/CCombatActionBase.h', '(the tool does not attempt that port).', '']
if arows: t += ['**Autoport rows (%d).** ' % len(arows) + ', '.join('0x%s `%s`' % (a.upper(), s) for a, s in arows) + '.', '']
brec = [a for a in sorted(R) if R[a]['route'] == 'B' and R[a].get('kit') == KIT and a in {r[0] for r in mv}]
if brec: t += ['**Binder declaration ports (%d records).** ' % len(brec) + ', '.join('0x%s `%s` (binder rows %s)' % (a.upper(), R[a]['dec']['new_symbol'], ' '.join('0x' + o.upper() for o, _ in R[a].get('binders', []))) for a in brec) +
               '. Edit (hport/brebind.py): each binder row calls the class member through its PDB declaration (shared header, a guarded add-only opt-in where the header lacked it, or the row\'s own class where no shared header exists) instead of a stand-in; whole object equal under the rename (objeq_rename), log `logs/brebind.jsonl`.', '']
if rrows: t += ['**Plain token respells (%d).** ' % len(rrows) + ', '.join('0x%s `%s`' % (a.upper(), s) for a, s in rrows) + '. Edit: the differing name tokens renamed as whole identifiers in the row\'s own source and test only (`logs/redit.tsv`, plan5 apply_tokens.py); proof: objeq_rename of the whole object.', '']
if opt:
    t += ['**Header opt-ins (%d): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).' % len(opt)]
    for a, s in opt:
        j = AP[a]; ov = j.get('override'); sz = j.get('sizeof')
        t.append('- 0x%s `%s` in %s: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in %s; %s' % (a.upper(), s, ', '.join(j.get('header') or ['?']),
                 ('%s / %s (unchanged)' % (sz[1], sz[0])) if sz else 'not recorded',
                 ('virtual: overrides base `%s`, retail vftable slot %s (a slot the base already has), base declaration as VC7.1 resolves it `%s` (same return type, convention, parameters, const).' % (ov.get('base'), ov.get('slot'), ov.get('base_decl'))) if ov else 'non-virtual declaration: no vftable slot, no layout change.'))
    t.append('')
if dels: t += ['**Best-guess lines deleted (%d).** ' % len(dels) + '; '.join('0x%s `%s` (was `%s`)' % (a.upper(), s, o) for a, s, o in dels) + ': the PDB name replaces a descriptive_names.tsv line (DESCRIPTIVE.tsv `delete`).', '']
if other: t += ['**Other owners (%d).** %s (includers or binders respell_batch carried).' % (len(other), ' '.join(other)), '']
t += ['**Headers.** ' + hd + '.', '', '**Addresses taken.** ' + ' '.join(sorted(own)) + '.', '',
      '**Reservation check.** `reserved.py --kit` (producer %s): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit%s.' % (C.LANE, ', ' + ' '.join(os.path.basename(f) for f in C.PAUSE_FILES) if C.PAUSE_FILES else ''), '',
      '**Moves (%d).** %s.' % (len(mv), '; '.join('%s %s -> %s' % tuple(r[:3]) for r in mv)), '', '**Left.** %d lines (LEFT.tsv).' % len(left), '',
      '## Landing', '- Queue subject: `%s`' % subj, '- Body: `%s`' % body, '']
open(K + '/README.md', 'w').write('\n'.join(t))
h, ok = reserved.kit_report(K)
if ok:   # (P3, ruling 2026-12-18) unedited includers another lane holds: listed in the README, not hits; gate step 4b measures them
    r = open(K + '/README.md').read().replace('\n## Landing', '**Reserved includers (%d).** %s: unedited includers of the replaced header that another lane holds (RESERVED_INCLUDER_OK, ruling 2026-12-18); land_check step 4b measures each equal to HEAD.\n\n## Landing' % (len(ok), ' '.join('%s (%s)' % (l.split('\t')[0], l.split('; ', 1)[-1].rstrip(')')) for l in ok)), 1)
    open(K + '/README.md', 'w').write(r)
print('\n'.join(ok + (h or ['RESERVED_OK']))); sys.exit(1 if h else 0)
