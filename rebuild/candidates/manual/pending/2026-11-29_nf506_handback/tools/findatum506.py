#!/usr/bin/env python3
"""findatum506.py <b> (NF506 item 2): finalize a datum-binder batch (datum506 / datum506g) by script, as NF505's B2. Per row: ACCEPT when
vland HEAD = new (MATCH / RELOCATION_MATCH, PASS), r449d strict not worse (HEADER_POLICY both sides is debt by class, RHP6-1), objgate
ALL_EQ under the rename, name_gate NO_WORSE, pk BAD 0; else HOLD. Writes RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv (header only: no self
changes), HOLDS.tsv, TABLE_CHANGES.tsv (the row's old-spelling line at the datum: `delete` when the table already binds the PDB spelling
there (the row's binding becomes a sidecar witness, R501-1), else `replace`), DATUM_WITNESSES.tsv (row, datum, PDB symbol,
naming_status.row_sha1 of the NEW row text: raw sha1, the row includes no compiled file), head/payload.json (HEAD payload of the
ACCEPT rows; the oracle stays in work/)."""
import os, re, sys, json, hashlib, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = f'{W}/batches/{b}'
def grades(f):
    g = {}
    for l in (open(f, errors='replace') if os.path.exists(f) else []):
        m = re.match(r'^([0-9a-f]{8})\s+(\S+)\s+(\S+)', l)
        if m and m.group(2) != 'WARN': g.setdefault(m.group(1), (m.group(2), m.group(3)))
    return g
vh, vn = grades(f'{W}/work/vland_{b}h.log'), grades(f'{W}/work/vland_{b}n.log')
sh_, sn_ = grades(f'{W}/work/strict_{b}h.log'), grades(f'{W}/work/strict_{b}n.log')
og = open(f'{W}/work/og_{b}.out').read(); ng = open(f'{W}/work/ng_{b}.out').read(); pk = open(f'{W}/work/pk_{b}.out').read()
table = collections.defaultdict(list)
for l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) > 2: table[f[0]].append((f[1].lower(), f[2].lower()))
ren = [l.split('\t') for l in open(f'{B}/renames.tsv').read().splitlines() if l]
res, tc, dw, hold, acc = [], [], [], [], []
PAIRS = set()
if os.path.exists(f'{B}/evidence/PAIRS_NEW.tsv'):
    for l in open(f'{B}/evidence/PAIRS_NEW.tsv').read().splitlines()[1:]:
        f = l.split('\t')
        if len(f) > 2: PAIRS.add((f[0], f[1], f[2]))
for a, old, new, D in ren:
    why = []
    if not (vh.get(a) == vn.get(a) and vn.get(a, ('',))[0] in ('MATCH', 'RELOCATION_MATCH') and vn[a][1] == 'PASS'): why.append(f'vland {vh.get(a)} -> {vn.get(a)}')
    if sh_.get(a, ('-',))[0] != 'HEADER_POLICY' and sn_.get(a, ('-',))[0] == 'HEADER_POLICY': why.append('strict worse')
    if not re.search(r'^' + a + r'\tALL_EQ', og, re.M): why.append('objgate not ALL_EQ')
    if 'NO_WORSE' not in ng: why.append('name_gate')
    if 'BAD 0' not in pk: why.append('pk')
    note = f'{b}: NF506 item 2 (F505-1 / F505-2): the stand-in static Instance respelled onto the datum 0x{D.upper()}\'s PDB name PClass (private static) in the row\'s own local CTBaseSingleton model'
    if why: hold.append((a, '; '.join(why))); res.append((a, 'HOLD', old, new, note + ' -- HOLD ' + '; '.join(why))); continue
    acc.append(a); res.append((a, 'ACCEPT', old, new, note))
    for tg, w in table.get(old, []):
        if w != a: continue
        if (tg, w) in table.get(new, []) or any(t2 == tg for t2, _ in table.get(new, [])):
            tc.append(('delete', old, tg, w, f'NF506 {b}: 0x{a.upper()} now binds the PDB datum {new} (reloc_identity, evidence/PAIRS_NEW.tsv); the table already binds that spelling at 0x{tg.upper()}, so this binding is a sidecar witness (DATUM_WITNESSES.tsv, R501-1)'))
        else: tc.append(('replace', f'{old} -> {new}', tg, w, f'NF506 {b}: 0x{a.upper()} now binds the PDB datum spelling'))
    if (a, new, D) not in PAIRS:   # NF506: a sidecar witness only where the row's compiled LEAF binds the datum (reloc_identity)
        print('no leaf binding of the datum for', a, '(no DATUM_WITNESSES line; the binding sits in an inline copy)'); continue
    sha = hashlib.sha1(open(f'{B}/rows/{a}.cpp', 'rb').read()).hexdigest()
    dw.append((a, D, new, sha, f'NF506 {b}: the row\'s compiled leaf binds this datum (reloc_identity, evidence/PAIRS_NEW.tsv); a second witness of an existing (symbol, target) pair (R501-1)'))
w = lambda p, h, rows: open(p, 'w').write(h + '\n' + ''.join('\t'.join(r) + '\n' for r in rows))
w(f'{B}/RESULTS.tsv', 'address\tverdict\told\tnew\treason', res)
w(f'{B}/UNITS.tsv', 'address\tunit', [(a, D) for a, _, _, D in ren if a in acc])
w(f'{B}/SELF_SYMBOLS.tsv', 'address\tsymbol\tstatus\tleaf_given\tcurrent_line', [])
open(f'{B}/HOLDS.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in hold))
w(f'{B}/TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote', tc)
w(f'{B}/HAND_TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote', [])
w(f'{B}/DATUM_WITNESSES.tsv', 'row\tdatum_target\tsymbol\trow_sha1\tnote', dw)
open(f'{B}/rows.txt', 'w').write(''.join(a + '\n' for a in acc))
p = json.load(open(f'{W}/work/p_{b}h/payload.json')); p['result']['authored'] = [x for x in p['result']['authored'] if x['address'] in acc]
os.makedirs(f'{B}/head', exist_ok=True); json.dump(p, open(f'{B}/head/payload.json', 'w'))
print(b, 'accept', len(acc), 'hold', hold, 'table', len(tc), 'witness lines', len(dw))
