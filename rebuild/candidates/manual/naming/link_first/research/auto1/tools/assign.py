#!/usr/bin/env python3
"""assign.py : the AUTO1 resolver's routing layer. Every open link-breaking address (groups 1-3) gets exactly one method:
kit:<KIT> (queued / paused kit), an automatic method (gen_tinst*, gen_selfonly, decl_move ...), hand:<reason> or blocked:<reason>.
Inputs (all in $S/auto1/work unless noted): open39.tsv, ushape.tsv, icf.tsv, pid3_tier.tsv, decl.jsonl, ustd.jsonl, FZ2 targets.json,
GEN4 tables ($S/gen4), LF22 HELD_ROWS, PB1 lists. Output: $S/auto1/ASSIGN.tsv (address group status bucket method reason) + counts."""
import csv, json, collections, os, sys
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; A = S + '/auto1/work/'
LFS = '/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/state/'
def tsv(p): return list(csv.DictReader(open(p), delimiter='\t'))
op = tsv(A + 'open39.tsv')
bk = {t['addr']: t['bucket'] for t in json.load(open(S + '/fz2/work/targets.json'))}
bpr = {}
for l in open(A + 'bprobe.jsonl'):
    d = json.loads(l); bpr[d['addr']] = d.get('bucket', 'exc')
    if d.get('bucket') in ('PID', 'U', 'SDF', 'SID', 'PDF') and bk.get(d['addr'], '-') in ('-', 'PID'): bk[d['addr']] = d['bucket']   # AUTO1 re-probe at HEAD (rows FZ2 never covered / with no identical binder at r37)
ush = {r['address']: r for r in tsv(A + 'ushape.tsv')}
icf = {r['address']: r for r in tsv(A + 'icf.tsv')}
pid = {r['address']: r for r in tsv(A + 'pid3_tier.tsv')}  # tinst3 results with the specialization-drop rerun merged (pid3b.jsonl)
pidin = set(l.split()[0] for l in open(A + 'pid_in.txt'))
dec = collections.defaultdict(list)
for l in open(A + 'decl.jsonl'): d = json.loads(l); dec[d['T']].append(d)
ust = {}
for l in open(A + 'ustd.jsonl'): d = json.loads(l); ust[d['T']] = d
ag = {r['address']: r['route'] for r in tsv(S + '/gen4/AGENT_ROWS.tsv')}
ex = {r['address']: r['reasons'] for r in tsv(S + '/gen4/EXCLUDED.newmap.tsv')}
ev = {r['address']: r for r in tsv(S + '/gen4/EVIDENCE_NEWMAP.tsv')}
held = {r['address']: r for r in tsv(S + '/p9_lf22/HELD_ROWS.tsv')}
sorej = {}
for l in open(S + '/gen4/so/SO_REJECT.tsv'):
    q = l.rstrip('\n').split('\t'); sorej[q[0]] = q[1] if len(q) > 1 else ''
soag = {r['address']: r['reason'] for r in tsv(S + '/gen4/so/SO_AGENT.tsv')}
def lst(n): return set(x.strip() for x in open(LFS + 'PB1/lists/' + n) if x.strip())
pb_gen, pb_hand, pb_tres = lst('TO_GEN4_addresses.txt'), lst('MP_HAND_addresses.txt'), lst('TINST_RESIDUE_addresses.txt')
landed = set(x.strip() for x in open(A + 'landed_after_r39.txt') if x.strip())   # rows of real landings after the census sha (git log land:, not queue)
out = []; 
def put(r, b, m, why):
    if r.get('claims') and not m.startswith('kit:'): why += ' [claimed by a paused lane: %s; release needed]' % r['claims'][:50]
    out.append((r['address'], r['group'], r['status'], b, m, why))
for r in op:
    a, st, g = r['address'], r['status'], r['group']; b = bk.get(a, '-')
    if r['kit']: put(r, b, 'kit:' + r['kit'], r['kit_kind'] + ' kit (not a new method)'); continue
    if a in landed: put(r, b, 'landed_after_census', 'a kit that landed after the census sha edited this row (LF22_TINST_A1 and others): re-check at the next refresh'); continue
    if a in held: put(r, b, 'hand:held_LF22', 'LF22 held: ' + held[a]['reason'][:80]); continue
    if st in ('rtti_conflict', 'split_pdb_multi'): put(r, b, 'blocked:evidence_conflict', st + ' (the evidence itself conflicts)'); continue
    if st in ('agree_unverified', 'rtti_identified'): put(r, b, 'hand:verify_name', st + ': a name exists, needs its proof'); continue
    if st == 'standin':
        if a in ag: put(r, b, 'hand:' + ag[a].split(' (')[0].replace(' ', '_'), 'GEN4 AGENT_ROWS route: ' + ag[a]); continue
        x = ex.get(a, '')
        if 'main_hold' in x: put(r, b, 'blocked:main_hold', 'GEN main hold family (gen1 MAIN_HOLD)'); continue
        if 'B_claims' in x or x.startswith('state'): put(r, b, 'blocked:other_lane', 'claimed by B or another lane state: ' + x[:60]); continue
        if 'real_name_possible' in x: put(r, b, 'hand:real_name_possible', x[:100]); continue
        if 'callee_evidence' in x: put(r, b, 'hand:callee_fixes_T', x[:100]); continue
        if x.startswith('evidence') or 'evidence:' in x: put(r, b, 'hand:name_evidence', x[:100]); continue
        if x: put(r, b, 'hand:gen_excluded', x[:100]); continue
        rc = ev.get(a, {}).get('recipe', '')
        if rc == 'R4_MAP_PROVEN': put(r, b, 'hand:map_name', 'symbol map P1-P3 name (owner: map outranks catalog): rename with the map name'); continue
        put(r, b, 'hand:standin_' + (rc or 'noevidence'), 'GEN4 recipe ' + (rc or '-')); continue
    # split rows
    if a in pb_hand: put(r, b, 'hand:PB1_port', 'PB1 hand-port list (MP_HAND)'); continue
    if b == 'PID':
        p = pid.get(a)
        if not p: put(r, b, 'hand:pid_no_binder', 'no identical pick-any binder found for the tinst input'); continue
        t = p['tier']
        if t == 'A': put(r, b, 'gen_tinst', p['form'] + ' form, tier A (declarations only over shared headers)'); continue
        if t == 'B': put(r, b, 'gen_tinst_cleanup', p['form'] + ' form, tier B (binder row-local model, LOCAL_MODEL_CLEANUP); blocked at gate step 4 until verify_and_land strict honours LOCAL_MODEL_CLEANUP (P2: 11 of 11 refused)'); continue
        if t == 'C_multi': put(r, b, 'hand:tinst_third_multitarget', p['form'] + ' form passes; a third caller spelling is bound at several addresses (group 3): those callers need respells'); continue
        if t == 'A_local': put(r, b, 'gen_tinst_bestguess', p['form'] + ' form, declarations only, but the caller spelling rests on a row-local model (best-guess descriptive name)'); continue
        if t == 'C': put(r, b, 'gen_tinst_alias', p['form'] + ' form, tier C: a third (made-up) caller spelling is left to the alias table (link-fix)'); continue
        if t == 'D': put(r, b, 'gen_tinst_standin', p['form'] + ' form passes; the caller spelling carries a stand-in token: consistent and link-fixed, the tracker reads standin'); continue
        if t == 'X2': put(r, b, 'hand:tinst_X_is_other_self', p['form'] + ' form passes, but the caller spelling is already another address\'s self (one name, one address)'); continue
        if t == 'O': put(r, b, 'hand:tinst_old_self_binders', p['form'] + ' form passes, but a binder still spells the old self (exact-spelling-binder rule: retype it in the kit)'); continue
        if t == 'S': put(r, b, 'hand:pid_self_already_X', 'the HEAD self already is the caller spelling; the split comes from another spelling'); continue
        put(r, b, 'hand:tinst_fail', 'tinst3 %s: %s' % (p['form'], p['status'])); continue
    if b in ('SDF', 'SID'):
        l = dec.get(a, [])
        dok = l and all(d.get('decl') == 'DECL_OK' for d in l)
        mok = b == 'SID' and l and all(d.get('move') in ('MOVE_MATCH', 'MOVE_RM') and d.get('ident_B') and not d.get('strong_other') for d in l)
        if dok and mok: put(r, b, 'gen_decl_move', 'every strong copy declares cleanly (rest_equal) and the copy moves to the row identical to retail'); continue
        if dok: put(r, b, 'hand:decl_then_respell', 'declaration edit passes (rest_equal); the self respell is still a shape edit'); continue
        why = collections.Counter(d.get('decl') for d in l).most_common(1)
        put(r, b, 'hand:strong_copy', 'declaration edit fails: %s (deleting the copy changes other functions of the binder)' % (why[0][0] if why else '-')); continue
    if b == 'PDF': put(r, b, 'hand:R4b_differing_pickany', 'a binder emits a differing pick-any copy (R4b declaration or a port)'); continue
    if b == 'U':
        u = ush.get(a, {}); i = icf.get(a, {}); pdbk = i.get('self_pdb', '?') + i.get('caller_pdb', '?')
        if pdbk == 'yy': put(r, b, 'blocked:two_proven_names', 'self and caller spellings are both PDB names (one address, two retail functions)'); continue
        if a in pb_gen: put(r, b, 'gen_selfonly', 'PB1 hand-back (cheaper edit, no name evidence): generated self, callers through the alias table'); continue
        if a in sorej and 'special-member' in sorej[a]: put(r, b, 'owner:class_rename', 'special-member stand-in self (??0/??1 of a stand-in class): needs the class-rename path (off)'); continue
        if a in soag and soag[a].startswith('map'): put(r, b, 'hand:map_name', 'symbol map name for the self: ' + soag[a][:60]); continue
        if a in soag and soag[a].startswith('caller spelling'): put(r, b, 'hand:caller_fixes_T', 'caller spelling is a std / template instance: rehost the body under it'); continue
        if pdbk == 'ny': put(r, b, 'hand:self_to_pdb', 'caller spells the PDB name; the self must take it (shape: %s)' % u.get('shapes', '?')); continue
        if pdbk == 'yn': put(r, b, 'hand:callers_to_pdb', 'self is the PDB name; callers spell another (shape: %s)' % u.get('shapes', '?')); continue
        put(r, b, 'hand:U_' + (u.get('shapes', '?').split(',')[0] if u else 'noshape'), 'no name evidence on either side (%s); cheaper edit + created name by hand' % u.get('shapes', '?')); continue
    if bpr.get(a) == 'many_binders': put(r, b, 'hand:many_binders', 'more than 20 binders (not probed by FZ2 or AUTO1)'); continue
    put(r, b, 'hand:no_binder_probe', 'no binder probe for this row (bucket %s, AUTO1 probe %s)' % (b, bpr.get(a, '-')))
w = open(S + '/auto1/ASSIGN.tsv', 'w'); w.write('address\tgroup\tstatus\tbucket\tmethod\treason\n')
for o in out: w.write('\t'.join(o) + '\n')
w.close()
c = collections.Counter(o[4] for o in out); print(len(out), 'addresses')
for k, v in sorted(c.items(), key=lambda x: (-x[1], x[0])): print('%5d %s' % (v, k))
