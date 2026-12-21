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
tier2 = {r['address']: r for r in tsv(A + 'tier2.tsv')}   # AUTO1 run 2: tier + direction + spelling class + pre-gate screens (tools/tier2.py)
pilot = {}; pilot_gen = {}; pilot_thin = {}   # pilot fates: any (for the note), generator kits (P1, P2, P4), thin-home kit (P3)
if os.path.exists(A + 'pilot_fate.tsv'):
    for l in open(A + 'pilot_fate.tsv'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 2 and q[0] != 'address':
            pilot[q[0]] = q[1] + ' ' + q[2]; (pilot_thin if 'HTHIN' in q[1] else pilot_gen)[q[0]] = q[2]
def stopped(f): return bool(f) and 'GATES_PASS' not in f and 'pending' not in f
thin = {r['address']: r for r in tsv(A + 'thin_tier.tsv')} if os.path.exists(A + 'thin_tier.tsv') else {}   # tools/thin_tier.py (probe3)
sidthin = {r['address']: r for r in tsv(A + 'sid_thin_tier.tsv')} if os.path.exists(A + 'sid_thin_tier.tsv') else {}   # tools/sid_thin_tier.py
PB1_TOK = set('0044c57d 004d4033 006bfb10 006d5ac0 00708a30 0070d510 008fcf30'.split())   # PB1 STATE: token-respell candidates stopped by the header policy, not claimed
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
        t2 = tier2.get(a); th = thin.get(a, {}).get('thin', '')
        READY = ('ready', 'closure_ready', 'ready_madeup', 'closure_madeup')
        f6 = th.endswith('_f6'); th = th[:-3] if f6 else th
        if th in ('thin_ready', 'thin_madeup', 'thin_alias', 'thin_standin') and not (t2 and t2['verdict'] in READY + ('alias', 'standin', 'closure_alias', 'closure_standin')):
            pg = (' [pilot: %s]' % pilot[a]) if a in pilot else ''
            was = 'the generator fails here (tinst3 %s)' % p['status'] if not t2 else 'the generated self would need tool fix F1 (strict headers)' if 'needs_verifier' in t2['verdict'] else 'generator verdict %s' % t2['verdict']
            if stopped(pilot_thin.get(a)) and not f6: put(r, b, 'hand:thin_pilot_stop', 'thin home passes the screens, but the P3 pilot stopped it: ' + pilot_thin[a]); continue
            m_ = {'thin_ready': 'gen_thin', 'thin_madeup': 'gen_thin_madeup', 'thin_alias': 'gen_thin_alias', 'thin_standin': 'gen_thin_standin'}[th]
            if f6: m_ += '_f6'
            q_ = {'thin_ready': '', 'thin_madeup': ' (made-up scope: owner Q2)', 'thin_alias': ' (third caller spelling left to the alias table: owner Q1)', 'thin_standin': ' (stand-in token in the spelling: owner Q1)'}[th]
            put(r, b, m_, 'thin home: the row becomes an Option S thin row of its binder 0x%s, whose unit already emits the caller spelling as an identical pick-any copy (pl_hthin / respell_batch --hthin, edit none); %s%s%s%s' % (thin[a]['binder'], was, q_, '; the HEAD row and the binder copy name a callee differently, so the stock --hthin proof fails: needs tool change F6 (callee HAND pairs in the thin leaf map)' if f6 else '', pg)); continue
        if not t2: put(r, b, 'hand:tinst_fail', 'tinst3 %s: %s; thin home: %s' % (p['form'], p['status'], th or 'not probed')); continue
        v, tr, xc = t2['verdict'], t2['tier'], t2['xclass']; pg = (' [pilot: %s]' % pilot[a]) if a in pilot else ''
        base = '%s form, tier %s, caller spelling %s' % (p['form'], tr, xc)
        if v in ('ready', 'closure_ready', 'ready_madeup', 'closure_madeup', 'alias', 'standin') and stopped(pilot_gen.get(a)):
            put(r, b, 'hand:tinst_pilot_stop', base + ': passes the screens, but a generator pilot stopped it: ' + pilot_gen[a]); continue
        if v in ('ready', 'closure_ready'): put(r, b, 'gen_tinst', base + ': passes every pre-gate screen (direction, 3c, strict header, 6, 6b, 8)' + (' with its callee row in the same kit' if v.startswith('closure') else '') + pg); continue
        if v in ('ready_madeup', 'closure_madeup'): put(r, b, 'gen_tinst_madeup', base + ': passes every screen, but the spelling rests on a made-up scope (address-named namespace or invented class): owner Q2' + pg); continue
        if v in ('needs_verifier', 'closure_needs_verifier'): put(r, b, 'gen_tinst_cleanup', base + ': gains a LOCAL_MODEL_CLEANUP model on a row clean at HEAD: refused by the strict regrade (step 4) until tool fix F1' + (' (third caller spelling left to the alias table: also Q1)' if tr == 'C' else '') + pg); continue
        if v in ('alias', 'closure_alias'): put(r, b, 'gen_tinst_alias', base + ': a third made-up caller spelling is left to the alias table (link-fix, owner Q1)' + pg); continue
        if v in ('standin', 'closure_standin'): put(r, b, 'gen_tinst_standin', base + ': the caller spelling carries a stand-in token (link-fix, owner Q1)' + pg); continue
        if v == 'done_self_is_X': put(r, b, 'hand:pid_self_already_X', 'the HEAD self already is the caller spelling; the split comes from another spelling'); continue
        why = {'hand:wrong_direction': 'the HEAD self is a PDB-set spelling held nowhere else (or the map names another): the callers are wrong, not the self (%s)' % t2['direction'],
               'hand:X_is_other_self': 'the caller spelling is already another address\'s self (gate step 3c)',
               'hand:old_self_binders': 'a binder still spells the old self (exact-spelling-binder rule: retype it in the kit)',
               'hand:third_multitarget': 'a third caller spelling is bound at several addresses (group 3)',
               'hand:differing_definer': 'a landed non-binder row emits a differing, referenced pick-any copy of the caller spelling (gate step 6b)',
               'hand:vftable': 'the generated object defines a vftable under a made-up class (gate step 6, vtgate2: P1 5 of 5 BAD)',
               'hand:pk_debt': 'the generated object emits a pick-any copy that differs from retail and that HEAD lacks under that name (respell_batch / gate step 5; P4 14 of 24): needs a PK_DEBT booking (--pk-debt, the LF22_RBDEBT route, not yet gated) or the copy fixed first',
               'hand:has_includer': 'a landed thin row includes this row\'s source: replacing it breaks the includer (P4 gate step 4, regrade 7 of 8); carry the includer in the kit by hand',
               'hand:callee_outside_pool': 'the new leaf gives a callee outside the pool a second spelling (gate step 8): respell the callee first',
               'hand:callee_cycle': 'callee closure cycle', 'hand:probe_fail': 'pre-gate probe failed'}.get(v, v)
        put(r, b, v.replace('hand:', 'hand:tinst_'), base + ': ' + why + ('; thin home: ' + th if th else '') + pg); continue
    if b in ('SDF', 'SID'):
        l = dec.get(a, [])
        sc_ = sidthin.get(a, {}).get('class', '')
        if sc_ == 'ok_AB': put(r, b, 'gen_sid_thin', 'thin home with the inline edit (pl_hthin edit inline): every strong copy becomes pick-any with the rest of its object unchanged, and the row becomes a thin row of binder 0x%s; compile-level dry run only, no gate pilot (estimate)' % sidthin[a]['binders'].split(',')[0]); continue
        if sc_ == 'ok_C': put(r, b, 'gen_sid_thin_alias', 'thin home with the inline edit passes the compile-level dry run; a third caller spelling stays (alias table): owner Q1; no gate pilot (estimate)'); continue
        dok = l and all(d.get('decl') == 'DECL_OK' for d in l)
        mok = b == 'SID' and l and all(d.get('move') in ('MOVE_MATCH', 'MOVE_RM') and d.get('ident_B') and not d.get('strong_other') for d in l)
        if dok and mok: put(r, b, 'gen_decl_move', 'every strong copy declares cleanly (rest_equal) and the copy moves to the row identical to retail'); continue
        if dok: put(r, b, 'hand:decl_then_respell', 'declaration edit passes (rest_equal); the self respell is still a shape edit'); continue
        why = collections.Counter(d.get('decl') for d in l).most_common(1)
        put(r, b, 'hand:strong_copy', 'declaration edit fails: %s (deleting the copy changes other functions of the binder)' % (why[0][0] if why else '-')); continue
    if b == 'PDF': put(r, b, 'hand:R4b_differing_pickany', 'a binder emits a differing pick-any copy (R4b declaration or a port)'); continue
    if a in PB1_TOK: put(r, b, 'gen_tokresp_cleanup', 'PB1 token-respell candidate stopped by the header policy (STATE_PB1): needs tool fix F1; not re-measured here (estimate)'); continue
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
