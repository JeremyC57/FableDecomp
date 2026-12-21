#!/usr/bin/env python3
"""resolver_table.py : brief item 2.1 as a measurement. For every free open address (ASSIGN.tsv, not in a kit): is the canonical name
decidable by the rules (which evidence decides it), and is the edit set single and mechanical (a tool emits it and it passes the screens)?
name: pdb (the tracker's PDB spelling) / map (symbol map P1-P3) / rtti (vftable class) / caller (the one caller spelling whose copy is
identical to retail, or the PDB / header-made spelling a caller uses) / generated (no evidence anywhere: a created name is allowed) /
judgement (evidence exists but an agent must weigh it: twins, callee fixes T, element runs, hints) / conflict (the evidence conflicts).
edit: mechanical (gen_* method) / ruling (mechanical after an owner answer or a tool fix) / port (source edits no tool makes) / none."""
import csv, collections
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/'
def name_of(m, r):
    if m.startswith('blocked:evidence_conflict') or m.startswith('blocked:two_proven'): return 'conflict'
    if m in ('gen_tinst_madeup', 'gen_thin_madeup', 'gen_tinst_standin', 'gen_thin_standin', 'gen_selfonly') or m.startswith('hand:U_') or m.startswith('hand:standin_R9') or m.startswith('hand:standin_R8'): return 'generated'
    if m.startswith('gen_tinst') or m.startswith('gen_thin') or m.startswith('gen_sid') or m in ('gen_decl_move', 'hand:decl_then_respell') or m.startswith('hand:tinst_') or m.startswith('hand:thin_') or m in ('hand:R4b_differing_pickany', 'hand:strong_copy', 'hand:caller_fixes_T', 'hand:pid_self_already_X', 'hand:pid_no_binder'):
        return 'pdb' if r['status'] == 'split_fixable' else 'caller'
    if m in ('hand:self_to_pdb', 'hand:callers_to_pdb', 'gen_tokresp_cleanup', 'hand:PB1_port'): return 'pdb'
    if m in ('hand:map_name', 'hand:map_cand'): return 'map'
    if m in ('hand:dtor_named_vtable', 'hand:verify_name', 'hand:vftable_slot', 'hand:dshow_vtable') or 'RTTI' in m: return 'rtti'
    if m.startswith('owner:class_rename') or m.startswith('blocked:main_hold') or m.startswith('blocked:other_lane'): return 'generated'
    return 'judgement'
def edit_of(m):
    if m in ('gen_tinst', 'gen_thin', 'gen_selfonly'): return 'mechanical'      # a gated method, no ruling and no tool change needed
    if m.startswith('gen_') or m.startswith('owner:'): return 'ruling'          # after an owner answer, a tool change (F1, F6), or by a method with no gate pilot yet
    if m.startswith('blocked:'): return 'none'
    return 'port'
t = collections.Counter(); n = 0
for r in csv.DictReader(open(S + 'ASSIGN.tsv'), delimiter='\t'):
    m = r['method']
    if m.startswith('kit:'): continue
    n += 1; t[(name_of(m, r), edit_of(m))] += 1
names = ['pdb', 'map', 'rtti', 'caller', 'generated', 'judgement', 'conflict']; edits = ['mechanical', 'ruling', 'port', 'none']
print('free addresses', n); print('name\\edit\t' + '\t'.join(edits) + '\tall')
for a in names: print(a + '\t' + '\t'.join(str(t[(a, e)]) for e in edits) + '\t' + str(sum(t[(a, e)] for e in edits)))
print('all\t' + '\t'.join(str(sum(t[(a, e)] for a in names)) for e in edits) + '\t' + str(n))
