#!/usr/bin/env python3
"""screen530.py: NF530 item 1 screen (no compile). Pool = NF528 B2 NOT_ADDED (71) + NF527 R527-1 (8). Per pair: landed row, OPEN.tsv
status, T3 lines (any column), slot spelling in a PDB set (which), other slot spellings bound to the same target (folded), NF529 candidate /
lock, open claims. Writes SCREEN.tsv (verdict per pair). Run from the repo root with python3 -I -B."""
import re, os, sys, glob
sys.path.insert(0, 'tools/decomp_pipeline'); import naming_status as ns
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; M = S + '/w22/agentNF530'
ent = ns.landed_rows()
pdb = {}
for f in ('egor_pdb_names', 'fablewin_pdb_names', 'egod_carved_names'):
    for l in open(f'ghidra_out/{f}.tsv', encoding='utf-8', errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('?'): pdb.setdefault(x, set()).add(f.split('_')[0])
op = {}
for l in open('rebuild/candidates/manual/naming/status/OPEN.tsv', encoding='utf-8').read().splitlines()[1:]:
    q = l.split('\t'); op[q[0]] = q
t3 = {}
for l in open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().splitlines()[1:]:
    q = l.split('\t')
    for x in set(re.findall(r'(?:0x)?([0-9a-fA-F]{8})\b', l)): t3.setdefault(x.lower(), []).append(q[0] + ':' + q[1])
n529 = {l.split('\t')[0] for l in open(S + '/w22/agentNF529/work_cands.tsv').read().splitlines()[1:]}
lk529 = set(re.findall(r'LOCKED ([0-9a-f]{8})', open(S + '/w22/agentNF529/LOCKS.txt').read()))
nm529 = {'0052e2f0', '0053fc30', '0055c8d0', '00739ee0', '0079bdf0', '007a50f0', '009ea230', '00abecf0', '0069b790', '008571a0', '0056e3e0',
         '0069df50', '007650d0', '00b1db00'}
notmine = {'004784e4', '0090119c', '005455f0', '0052eec0'}
for l in open(S + '/w22/agentNF528/batches/B2/rows.txt'): notmine.add(l.strip())
hq = set(re.findall(r'\b([0-9a-f]{8})\b', open('rebuild/candidates/manual/naming/HEADER_QUEUE.tsv').read().lower()))
pairs = []
for l in open(S + '/w22/agentNF528/batches/B2/evidence/slots/NOT_ADDED.tsv').read().splitlines():
    q = l.split('\t'); pairs.append(('nf528_not_added', q[0], q[3], q[4], q[10]))
for l in open(S + '/w22/agentNF527/work/slots_B1_other_adds_keep.tsv').read().splitlines():
    q = l.split('\t'); pairs.append(('r527_1', q[3], q[1], q[2], '-'))
D = S + '/r29/nf528land'
seen = {(p[2], p[3]) for p in pairs}
for b in ('post_B1', 'post_B2'):
    for l in open(D + '/' + b + '/derive/PAIRS.tsv').read().splitlines()[1:]:
        q = l.split('\t')
        if q[6] != 'other_spelling' and 'other_spelling' not in q: continue
        if (q[3], q[4]) in seen: continue
        seen.add((q[3], q[4])); pairs.append(('coord_' + b, q[0], q[3], q[4], q[11] if len(q) > 11 else '-'))
bysym = {}
for p in pairs: bysym.setdefault(p[3], set()).add(p[2])
out = open(M + '/SCREEN.tsv', 'w')
out.write('pool\twitness\tslot_symbol\ttarget\tvtable_slot\tstatus\tcur_self\tsource\tpdb_sets\tt3\tother_slot_spellings\tverdict\treason\n')
for pool, w, sym, t, vs in pairs:
    o = op.get(t); e = ent.get(t); src = e['Source'] if e else '-'
    st = o[1] if o else 'not_open'; cs = o[7] if o else '-'
    ps = ','.join(sorted(pdb.get(sym, ()))) or '-'
    tt = ','.join(t3.get(t, [])) or '-'
    oth = ','.join(sorted(s for s in bysym[t] if s != sym)) or '-'
    r = []
    if not e: r.append('no_landed_row')
    if not o: r.append('not_open(' + (('agree_pdb' if True else '')) + ')')
    if tt != '-': r.append('t3')
    if ps == '-': r.append('slot_not_in_pdb_set')
    if oth != '-': r.append('folded_other_slot_spelling')
    if o and o[6] and o[6] != sym: r.append('tracker_pdb_spelling_differs')
    if o and o[3].startswith('emit ') and not sym.startswith(o[3][5:]): r.append('tracker_emit_differs:' + o[3][5:60])
    if o and o[1] == 'rtti_identified' and o[3].startswith('emit ??_G') and sym.startswith('??_E') and sym[4:] == o[3][9:]: r = [x for x in r if not x.startswith('tracker_emit_differs')] + ['b2_alias_form']
    if t in n529 or t in lk529 or t in nm529: r.append('nf529')
    if t in notmine: r.append('not_mine')
    if t in hq: r.append('header_queue')
    if cs == sym: r.append('already_self')
    v = 'pass' if not [x for x in r if x != 'b2_alias_form'] else 'out'
    out.write('\t'.join([pool, w, sym, t, vs, st, cs, src, ps, tt, oth, v, ';'.join(r) or '-']) + '\n')
print('done')
