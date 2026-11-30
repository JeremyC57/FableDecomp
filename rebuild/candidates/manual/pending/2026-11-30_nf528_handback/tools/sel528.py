#!/usr/bin/env python3
"""sel528.py: NF528 item 3 selector. HP30 screen `declared == opt-in` pairs, with each row's current self (// Leaf:), catalog source,
and the reservations that exclude it (NF527 port screen candidates / named rows, HEADER_QUEUE, T3 queue, open claims, live locks, the
brief's not-yours list, already-PDB selves). Writes work/I3_SELECT.tsv. Run with python3 -I -B from the repo root."""
import re, os, sys, glob
sys.path.insert(0, 'tools/decomp_pipeline'); import naming_status as ns
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; M = S + '/w22/agentNF528'
ent = ns.landed_rows()
selfs = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: selfs[q[0]] = q[1]
pdb = set()
for f in ('egor_pdb_names', 'fablewin_pdb_names', 'egod_carved_names'):
    for l in open(f'ghidra_out/{f}.tsv', encoding='utf-8', errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('?'): pdb.add(x)
nf527 = set()
for l in open(S + '/w22/agentNF525/PORT_SCREEN.tsv'):
    q = l.split('\t')
    if len(q) > 11 and q[11] == 'candidate': nf527.add(q[0])
nf527 |= {'004b6aa0', '009a6b70', '0043b570', '0069b790', '008571a0', '0056e3e0', '0069df50', '007650d0'}
notmine = {'004e0d62', '009ac870', '0087fea0', '00834cc0', '00454f7c'}
hq = set(re.findall(r'\b([0-9a-f]{8})\b', open('rebuild/candidates/manual/naming/HEADER_QUEUE.tsv').read().lower()))
t3 = {}
for l in open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2:
        for x in {q[1].lower().replace('0x', '')} | {x.lower() for x in re.findall(r'0x([0-9a-fA-F]{8})', q[1] + ' ' + q[2])}: t3.setdefault(x, []).append(q[0])
newest = {}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv').read().splitlines():
    f = l.split('\t')
    if len(f) > 4: newest[(f[1], f[2])] = l
claims = [l for l in newest.values() if l.split('\t')[4] not in ('done', 'released') and 'NF528' not in l]
out = open(M + '/work/I3_SELECT.tsv', 'w')
out.write('target\tpair\tkind\tmacros\theader\tbucket\tcur_self\tsource\texclude\n')
for l in open(S + '/r29/HEADER_LANE_SCREEN_hp30.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if q[3] != 'opt-in': continue
    sym, t, hdr, kind, ev, bucket = q[0], q[1], q[2], q[4], q[5], q[6]
    m = re.match(r'with (\S+) \(opt-in (\S+)\)', ev); macros = m.group(1) if m else '?'
    e = ent.get(t); src = e['Source'] if e else '-'
    cur = '-'
    if e:
        try:
            txt = open('rebuild/src/compiled/' + src, encoding='utf-8', errors='replace').read()
            mm = re.search(r'^//\s*Leaf:\s*(\S+)', txt, re.M); cur = mm.group(1) if mm else 'ss:' + selfs.get(t, '-')
        except OSError: cur = '(no file)'
    ex = []
    if not e: ex.append('not_landed')
    if t in nf527: ex.append('NF527')
    if t in notmine: ex.append('not_yours')
    if t in hq: ex.append('HEADER_QUEUE')
    if t in t3: ex.append('T3:' + ','.join(t3[t]))
    if any(t in c.lower() for c in claims): ex.append('claim')
    o = f'{S}/w22/nflocks/{t}/owner'
    if os.path.exists(o) and open(o).read().strip() not in ('released', 'NF528'): ex.append('lock:' + open(o).read().strip())
    g = '??_G' + sym[4:] if sym.startswith('??_E') else sym
    if cur.replace('ss:', '') in (g, sym): ex.append('already_pdb')
    out.write('\t'.join([t, sym, kind, macros, hdr, bucket, cur, src, ','.join(ex) or '-']) + '\n')
