#!/usr/bin/env python3
"""fin528.py <b> <rows...>: hand-back TSVs for the ACCEPTed rows of batch <b> (rows.txt is rewritten to these rows): RESULTS, UNITS,
SELF_SYMBOLS, CATALOG (`scalar_deleting_destructor' -> the compiler's `scalar deleting destructor', A1's form), TABLE_CHANGES (slot pairs of
the rows' new objects, derive cn_<b>: `missing` + target self = that spelling, witness = the row), HAND_TABLE_CHANGES (emitters' HEAD objects,
derive cw_<b>: `missing` pairs whose target is a batch row and whose symbol is that row's ??_E/??_G, witness = the emitter). Old self from
the base tracker rec (self_leaf), never self_symbols alone (R507-4). Repo root, python3 -I -B."""
import sys, json, re, os
M = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF528'
b = sys.argv[1]; rows = sys.argv[2:]; B = f'{M}/batches/{b}'
rec = json.load(open(M + '/work/trk/base2/status/rec.json'))
cat = {l.split('\t')[0]: l.split('\t')[1] for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace') if '\t' in l}
reason = {}
if os.path.exists(B + '/REASONS.tsv'):
    for l in open(B + '/REASONS.tsv'): q = l.rstrip('\n').split('\t'); reason[q[0]] = q[1]
leaf = {a: re.search(r'^//\s*Leaf:\s*(\S+)', open(f'{B}/rows/{a}.cpp').read(), re.M).group(1) for a in rows}
open(B + '/rows.txt', 'w').write(''.join(a + '\n' for a in rows))
R = ['address\tverdict\told\tnew\treason']; U = ['address\tunit\tkind']; SS = ['address\tsymbol\tstatus\tleaf_given\tcurrent_line']
C = ['address\tcatalog_name\tmodule\tnote']
for a in rows:
    old = rec[a].get('self_leaf') or '-'; new = leaf[a]
    R.append('\t'.join([a, 'ACCEPT', old, new, reason.get(a, 'NF528 ' + b)])); U.append(f'{a}\t{a}\t-')
    SS.append('\t'.join([a, new, 'RELOCATION_MATCH', new, f'{a} | {old} | RELOCATION_MATCH | {cat.get(a, "-")}']))
    c = cat.get(a, '')
    if c.endswith("`scalar_deleting_destructor'"):
        n = c.replace("`scalar_deleting_destructor'", "`scalar deleting destructor'"); mod = n.rsplit('::', 1)[0].split('::')[-1]
        C.append('\t'.join([a, n, rec[a].get('module') or mod, f"was {c} (auto-re-candidates name; module unchanged): the compiler's spelling, as NF526 A1 / HP30's binders, so the strict STANDIN_LEAF warning clears"]))
for f, L in (('RESULTS', R), ('UNITS', U), ('SELF_SYMBOLS', SS), ('CATALOG', C)): open(f'{B}/{f}.tsv', 'w').write('\n'.join(L) + '\n')
def pairs(tag):
    p = f'{M}/rv/work/{tag}/derive/PAIRS.tsv'
    return [l.rstrip('\n').split('\t') for l in open(p)][1:] if os.path.exists(p) else []
T = ['action\tsymbol\ttarget\twitness\tnote']; seen = set(); other = []
for q in pairs('cn_' + b):
    w, s, t, where, sk = q[0], q[3], q[4], q[5], q[6]
    if w not in rows or where != 'missing': continue
    if sk == 'self' and (s, t) not in seen:
        seen.add((s, t)); T.append('\t'.join(['add', s, t, w, f'R495-2 slot line: the new object of row {w} emits {q[11]} = this symbol at retail target {t}, already that target\'s self ({q[8]}); no landed object recorded it (witness501s slots_obj cn_{b}, derive v base1 rec: missing); spelling count unchanged']))
    elif sk != 'self': other.append(q)
H = ['action\tsymbol\ttarget\twitness\tnote']
for q in pairs('cw_' + b):
    w, s, t, where = q[0], q[3], q[4], q[5]
    if t in rows and where == 'missing' and s[4:] == leaf[t][4:] and (s, t) not in seen:
        seen.add((s, t)); H.append('\t'.join(['add', s, t, w, f'R495-2 slot line (witnessed outside the run): the landed row 0x{w.upper()} object emits {q[11]} = this symbol (witness501s slots_obj on a fresh HEAD object, cw_{b}; derive: missing); retail target 0x{t.upper()} = the row, now its self (??_G, ??_E folded)']))
open(f'{B}/TABLE_CHANGES.tsv', 'w').write('\n'.join(T) + '\n'); open(f'{B}/HAND_TABLE_CHANGES.tsv', 'w').write('\n'.join(H) + '\n')
open(f'{B}/evidence/slots/NOT_ADDED.tsv', 'w').write(''.join('\t'.join(q) + '\n' for q in other))
print('rows', len(rows), 'table adds', len(T) - 1, 'hand adds', len(H) - 1, 'not added (other spelling / no self)', len(other))
