#!/usr/bin/env python3
"""status482.py: STATUS.tsv for every ENTRIES.tsv line (caller target caller_spelling status note).
done = an ACCEPT row of a batch whose renames.tsv carries (caller, caller_spelling, target); skipped-held = the ENTRIES stay-off column
(NF481 batch row, held / Codex-reserved / other owner's lock); per-row reasons for the CTCInventoryBase family lines not taken (REASON);
then shape classes by script: emitted ??_7 vftable spellings (R480-2), special members (R481-2), the rest not reached (ranked in
work/CLASS_RANK482.tsv, class port not started this round)."""
import csv, os, re, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
E = list(csv.DictReader(open(A + '/ENTRIES.tsv'), delimiter='\t'))
done = {}
for b in sorted(glob.glob(A + '/batches/*/')):
    rp = b + 'RESULTS.tsv'
    if not os.path.exists(rp): continue
    acc = {r['address'] for r in csv.DictReader(open(rp), delimiter='\t') if r['verdict'] == 'ACCEPT'}
    for l in open(b + 'renames.tsv'):
        q = l.rstrip('\n').split('\t')
        if q[0] in acc: done[(q[0], q[3], q[1])] = os.path.basename(b.rstrip('/'))
INV_PDEF = 'not reached (port): the row reads PDef (+0x68) through local CInventoryDef / CDefPointer models; the route is the shared base\'s landed _PDEF opt-in (CDefPointer<const CInventoryDef>, landed user 0x005A94BD) plus engine/CInventoryDef.h\'s retail-layout FULL / TRANSFER branch (ExperienceSpendTimeOffset +0x554, sizeof 0xA34 asserted): an ordinary port, next round'
INV_DEFCHAIN = 'not reached (port): besides the CTCInventoryBase_<X> stand-in base the row models CThing / CDefPointer / CDefClassBase / CCreatureDef (or CInventoryDef) locally; each has a shared header (r450b), so moving the base pulls the def / thing chain; next round, one sibling at a time on the landed 0x0061A6A0 define set'
INV_CTBASE = 'not reached (port): the row models CTCBase locally with stand-in v00.. slots and protected members (GetThingManager / PeekWorld); the port needs the shared CTCBase.h members those calls bind'
REASON = {
    '00574647': INV_PDEF, '0057469f': INV_PDEF, '005c2f27': INV_PDEF, '005ccf86': INV_PDEF, '006116e0': INV_PDEF,
    '00602f30': INV_CTBASE, '005fcb10': INV_CTBASE,
    '00582944': INV_DEFCHAIN, '0057713f': INV_DEFCHAIN, '0059c8f2': INV_DEFCHAIN, '005c3057': INV_DEFCHAIN, '005cd33f': INV_DEFCHAIN,
    '005f4a86': INV_DEFCHAIN, '00602e30': INV_DEFCHAIN, '0072dc70': INV_DEFCHAIN,
    '0056fdc3': 'not reached: GetInventoryText is QBE const in both PDBs; the row\'s base model is non-const with a CWideString return by value (needs the shared CWideString)',
    '005bdac5': 'not reached: GetInventoryText QBE const + the caller passes unsigned long (K) for the PDB long (J); a parameter retype, then the same port',
    '005bf77d': 'skipped-port: the stand-in GetAllItems has a body in the row (inline model, not a callee-only rebind; PDB parameter vector<pair<long,long>>&)',
    '004e7cc3': 'skipped-port (R480-2 / R481-2): ctor row; its emitted ??_7CTCInventoryClothing is a short COMDAT stand-in vftable (made-up slot names, selfcensus482 / work/g); the base ctor spelling and the sub-vftable name move only with a full slot-for-slot vftable port (NF320 Q1)',
    '00606d20': 'skipped-port (R480-2 / R481-2): ctor row; emits a short COMDAT stand-in ??_7CTCInventoryMap (1 slot, ?v00@CTCInventoryMap@@UAEXXZ); a full vftable port (NF320 Q1)',
    '0057832d': 'skipped-port (R480-2): ctor row; emits short COMDAT stand-in ??_7CTCInventoryExperience tables (?v00@CTCInventoryExperience@@...); a full vftable port (NF320 Q1), nf459 family',
}
SIBLING = set('0057469f 005ccf86 006116e0 00582944 0057713f 0059c8f2 005cd33f 005f4a86 00602e30 0072dc70 0056fdc3 005bdac5'.split())   # notes inferred from an opened sibling
out = ['caller\ttarget\tcaller_spelling\tstatus\tnote']; cnt = collections.Counter()
for r in E:
    k = (r['caller'], r['target'], r['caller_spelling'])
    if k in done: st, note = 'done', 'batch %s (class port onto engine/NInventory_CTCInventoryBase.h)' % done[k]
    elif r['stayoff']: st, note = 'skipped-held', r['stayoff']
    elif r['class'] in ('NInventory::CTCInventoryBase', 'CTCInventoryExperience') and r['caller'] in REASON:
        n = REASON[r['caller']]; st = n.split(' ')[0].rstrip(':') if n.startswith(('held', 'skipped-port', 'not')) else 'not-reached'
        st = {'held': 'skipped-held', 'not': 'not-reached'}.get(st, st); note = n
    elif r['pdb_spelling'].startswith('??_7'): st, note = 'skipped-port', 'R480-2: emitted (sub-)vftable spelling; the ctor row\'s base-chain model is the port (book on nf459\'s short-COMDAT-vftable line)'
    elif re.match(r'^\?\?(0|1|_G|_E|4)', r['pdb_spelling']): st, note = 'skipped-port', 'R481-2: special member / operator; class-model port'
    else: st, note = 'not-reached', 'ranked (work/CLASS_RANK482.tsv); class port not started this round'
    if r['caller'] in SIBLING and r['caller'] in REASON and st != 'done': note += ' [by sibling shape, row not opened]'
    cnt[st] += 1; out.append('\t'.join([r['caller'], r['target'], r['caller_spelling'], st, note]))
open(A + '/STATUS.tsv', 'w').write('\n'.join(out) + '\n'); print(cnt)
