#!/usr/bin/env python3
"""finthin506.py <b> [HOLD:<reason>] (NF506 items 3 / 4): finalize an Option S thin-row batch (thin506) by script, as NF505's T3. Per row:
the gates R505-4 / R503-1 name for a thin unit (objgate is not one: the thin object is the whole owner TU): vland HEAD = new grade
(MATCH / RELOCATION_MATCH, PASS) at the row's own address, the LANDVERIFY_STRICT_LEAF=1 grade PASS at its new Leaf, r449d strict not worse,
LEAF_RAW_EQUAL (the HEAD self leaf section v the thin object's new-leaf section), name_gate NO_WORSE, the old spelling's census NONE outside
the row. A batch-wide HOLD:<reason> (a ruling) marks every passing row HOLD with that reason. Writes RESULTS.tsv, UNITS.tsv (thin ->
owner), SELF_SYMBOLS.tsv, HOLDS.tsv, TABLE_CHANGES.tsv (lines witnessed by the row on its old self spelling: replace), HAND_TABLE_CHANGES
(empty), head/payload.json (HEAD payload of the rows)."""
import os, re, sys, csv, json, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = f'{W}/batches/{b}'
hold_all = sys.argv[2][5:] if len(sys.argv) > 2 and sys.argv[2].startswith('HOLD:') else ''
def grades(f):
    g = {}
    for l in (open(f, errors='replace') if os.path.exists(f) else []):
        m = re.match(r'^([0-9a-f]{8})\s+(\S+)\s+(\S+)', l)
        if m and m.group(2) != 'WARN': g.setdefault(m.group(1), (m.group(2), m.group(3)))
    return g
vh, vn = grades(f'{W}/work/vland_{b}h.log'), grades(f'{W}/work/vland_{b}n.log')
sl = grades(f'{W}/work/strictleaf_{b}n.log'); sh_, sn_ = grades(f'{W}/work/strict_{b}h.log'), grades(f'{W}/work/strict_{b}n.log')
lr = {r['address']: r['leaf_raw'] for r in csv.DictReader(open(f'{B}/evidence/LEAF_RAW_EQUAL.tsv'), delimiter='\t')}
ng = open(f'{W}/work/ng_{b}.out').read()
refs = {r['symbol']: r for r in csv.DictReader(open(f'{W}/work/rs_{b}/REFS.tsv'), delimiter='\t')}
thin = {r['thin']: r for r in csv.DictReader(open(f'{B}/THIN.tsv'), delimiter='\t')}
table = collections.defaultdict(list)
for l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) > 2: table[f[0]].append((f[1].lower(), f[2].lower()))
cur = {}
for l in open('/home/user/FableDecomp/rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().splitlines()[1:]:
    f = l.split('\t'); cur[f[0]] = l
res, ss, un, hold, tc = [], [], [], [], []
for a, t in thin.items():
    old, new = t['old_self'], t['new_leaf']; why = []
    if not (vh.get(a) == vn.get(a) and vn.get(a, ('',))[0] in ('MATCH', 'RELOCATION_MATCH') and vn[a][1] == 'PASS'): why.append(f'vland {vh.get(a)} -> {vn.get(a)}')
    if sl.get(a, ('',))[0] not in ('MATCH', 'RELOCATION_MATCH') or sl[a][1] != 'PASS': why.append(f'strict leaf {sl.get(a)}')
    if sh_.get(a, ('-',))[0] != 'HEADER_POLICY' and sn_.get(a, ('-',))[0] == 'HEADER_POLICY': why.append('strict worse')
    if lr.get(a) != 'RAW_EQUAL': why.append(f'leaf raw {lr.get(a)}')
    if 'NO_WORSE' not in ng: why.append('name_gate')
    r = refs.get(old)
    if not r or r['status'] != 'NONE': why.append(f'old-spelling census {r and r["status"]} {r and r["addresses"]}')
    note = f'{b}: NF509: Option S thin row of 0x{t["owner"].upper()} (R505-4 / R496-1); Leaf {new}'
    if why or hold_all:
        rs = '; '.join(why) or hold_all; hold.append((a, rs)); res.append((a, 'HOLD', old, new, note + ' -- HOLD ' + rs))
        if why: continue
    else: res.append((a, 'ACCEPT', old, new, note))
    st = vn[a][0]; ss.append((a, new, st, new, cur.get(a, '').replace('\t', ' | ')))
    un.append((a, t['owner']))
    for tg, w in table.get(old, []):
        if w == a: tc.append(('replace', f'{old} -> {new}', tg, w, f'NF509 {b}: the thin row now binds its new leaf spelling'))
wr = lambda p, h, rows: open(p, 'w').write(h + '\n' + ''.join('\t'.join(r) + '\n' for r in rows))
wr(f'{B}/RESULTS.tsv', 'address\tverdict\told\tnew\treason', res)
wr(f'{B}/SELF_SYMBOLS.tsv', 'address\tsymbol\tstatus\tleaf_given\tcurrent_line', ss)
wr(f'{B}/UNITS.tsv', 'address\tunit', un)
open(f'{B}/HOLDS.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in hold))
wr(f'{B}/TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote', tc)
wr(f'{B}/HAND_TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote', [])
p = json.load(open(f'{W}/work/p_{b}h/payload.json')); os.makedirs(f'{B}/head', exist_ok=True); json.dump(p, open(f'{B}/head/payload.json', 'w'))
print(b, collections.Counter(r[1] for r in res), 'holds', hold, 'table', len(tc))
