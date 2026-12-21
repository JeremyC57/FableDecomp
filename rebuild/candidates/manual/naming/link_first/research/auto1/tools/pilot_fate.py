#!/usr/bin/env python3
"""pilot_fate.py : per-row fate of the AUTO1 gate pilots (work/pilot_fate.tsv: address, kit, fate, shippable, note), from the gate logs
saved in work/ (gate_summary.txt, saved/, gate_AUTO1_*). The fates were read from the logs by hand and are fixed here so the table can be
regenerated; P1's last gate and P3 are filled from their result files when present."""
import os, csv
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/'
def tsv(p): return {r['address']: r for r in csv.DictReader(open(p), delimiter='\t')}
T2 = tsv(S + 'work/tier2.tsv')
P2 = {'step 3c (the caller spelling is already another address\'s self)': '005cbdbd',
      'step 4 (strict regrade HEADER_POLICY: cleanup model on a row clean at HEAD)': '00429a79 00429a85 00429b52 00429cfb 0042b6dc 006856c0 006f8aa0 00b31a30 00b85b30 00b85ec0 00f27d10',
      'step 6b (a landed non-binder row emits a differing referenced pick-any copy)': '0042a168 0085e470 00bee7b0',
      'step 8 (a callee outside the kit gains a spelling)': '0085e410 0085e4c0 0086d9d0',
      'GATES_PASS': '00527c10 005659d0 005664b0 005bab9d 00613b20 00615360 007ca090 00808470 00819320 0085d870 00885d90 00a6b000 00c7b810 00c7b840 00c7b970 00cd4ea0 00cdbcc0'}
P1 = {'pre-gate tool rule (tier O: a binder still spells the old self)': '0085db50',
      'step 4 (strict regrade HEADER_POLICY: cleanup model on a row clean at HEAD)': '005697c0 00c30a40',
      'step 5 (unbooked no-home ??_G copy reached by the leaf)': '00c464f0',
      'step 6 (vtgate2 BAD: vftable under a made-up class)': '00c15100 00c2ab40 00c34780 00c373d0 00c37ec0',
      'step 8 (a callee outside the kit gains a spelling)': '0086d5e0'}
P1_LAST = '00430046 00450f50 0049b3b0 004df8e9 00526fe0 00528930 007a91a0 00828160 0085d680 00885e60 00ae4ea0 00af6f90 00b85ae0 00b95fa0 00b96150 00cb93e0'
p1res = open(S + 'work/p1_final.txt').read().strip() if os.path.exists(S + 'work/p1_final.txt') else 'gate pending'
P1[p1res] = P1_LAST
def ship(a, fate):
    if a == '0065d639' and 'GATES_PASS' in fate: return 'y', 'gate passes; the tracker reads catalog_standin until a MANIFEST_RELABEL line is added (the relabel step writes none for a free function)'
    """is a gate-passing row also allowed by the naming rules? (direction, one name one address, made-up scope, tier C/D ruling)"""
    if 'GATES_PASS' not in fate: return 'n', ''
    t = T2.get(a, {})
    if t.get('verdict') == 'hand:wrong_direction': return 'n', 'gate passes, but the HEAD self is a PDB-set spelling held nowhere else (%s): wrong direction' % t.get('direction')
    if t.get('verdict') == 'hand:X_is_other_self': return 'n', 'gate passes (the other self is not in self_symbols.tsv), but the spelling is already the self of another row: one name, two addresses'
    if t.get('tier') == 'C': return 'Q1', 'link-fix only: a third caller spelling stays (alias table)'
    if t.get('tier') == 'D': return 'Q1', 'link-fix only: the spelling carries a stand-in token (tracker reads standin)'
    if t.get('xclass') == 'madeup': return 'Q2', 'the spelling rests on a made-up scope (address-named namespace / invented class)'
    return 'y', ''
w = open(S + 'work/pilot_fate.tsv', 'w'); w.write('address\tkit\tfate\tshippable\tnote\n'); import collections; c = collections.Counter()
for kit, d in (('AUTO1_TINST_P2', P2), ('AUTO1_TINST_P1', P1)):
    for fate, rows in d.items():
        for a in rows.split():
            s, n = ship(a, fate); c[(kit, fate.split(' (')[0], s)] += 1
            w.write('\t'.join([a, kit, fate, s, n]) + '\n')
P3 = {'build: the --hthin leaf equality fails (the HEAD row and the binder copy name a callee differently; needs tool change F6)': '0042bec0 00476f4f 0056c820 0056cb60 0056dab0 00594e15 00629060 006951a0 00709840 007934f0 00798330 008fe93b 00b85b30 00be0bf0',
      'build: the thin home would inherit a strong data definition of the binder unit': '006da140',
      'step 4 (LINK_FAIL: the landed test prototypes the old self)': '0056c840',
      'step 6 (vtgate2 BAD: the binder unit has a vftable with a BAD slot; 1 by the gate, 1 by vtgate2.py on the gate objects)': '0083af60 0083b120'}
P3_LAST = '0043e430 00592495 006856c0 006f2bb0 006f8aa0 00708c20 008132d0 00929e60 0093e800 00a40250 00b31a30 00b85ec0 00b8ec90 00cb9c20 00cd22c0'
P3[open(S + 'work/p3_final.txt').read().strip() if os.path.exists(S + 'work/p3_final.txt') else 'gate pending'] = P3_LAST
P4 = {'build: a new NEQ pick-any copy (pk_all; HEAD debt renamed)': '00534da0 005e3110 005e36b0 00674d80 00766050 007660c0 0079ef30 007ab8a0 0080dff0 00828cd0 00882e50 00b6b700 00b6bab0 00b8ebc0',
      'build: no kit pair is respelt in the new object': '00ad5ce0',
      'build: leaf equality fails with no callee difference': '008ac5a0 00cd2d28',
      'step 4 (regrade 7 of 8: a landed thin row includes this row)': '00c17850',
      'step 4 (LINK_FAIL: the landed test prototypes the old self)': '005bb5ae'}
P4_LAST = '004518a0 004942c3 0065d639 00987700 00af40b0'
P4[open(S + 'work/p4_final.txt').read().strip() if os.path.exists(S + 'work/p4_final.txt') else 'gate pending'] = P4_LAST
TH = tsv(S + 'work/thin_tier.tsv') if os.path.exists(S + 'work/thin_tier.tsv') else {}
def ship_thin(a, fate):
    if 'GATES_PASS' not in fate: return 'n', ''
    t = TH.get(a, {}); th = t.get('thin', '')
    if th.startswith('hand:wrong_direction'): return 'n', 'wrong direction'
    if 'alias' in th or 'standin' in th: return 'Q1', 'link-fix only'
    if 'madeup' in th: return 'Q2', 'made-up scope'
    return 'y', ''
for kit, d, sf in (('AUTO1_HTHIN_P3', P3, ship_thin), ('AUTO1_TINST_P4', P4, ship)):
    for fate, rows in d.items():
        for a in rows.split():
            s, n = sf(a, fate); c[(kit, fate.split(' (')[0][:40], s)] += 1
            w.write('\t'.join([a, kit, fate, s, n]) + '\n')
w.close()
for k, n in sorted(c.items()): print(k, n)
