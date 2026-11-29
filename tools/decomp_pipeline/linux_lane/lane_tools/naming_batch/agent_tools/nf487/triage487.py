#!/usr/bin/env python3
"""triage487.py: TRIAGE.tsv for NF485's 159 residue-next lines (step 4). Reads input/STATUS.tsv (residue-next lines), work/rn3 (gen487 PLAN /
RESIDUE over work/ast_rn.jsonl, ADDR pilot rows on), work/pre_rn.log (precheck of generated rows) and the batch rows.txt files. Each line gets
class EXT (a generator extension can do it correctly), PORT (needs a header or class model: listed, not done), RESEARCH, or BATCH (in an
NF487 batch) with the gen487 reason."""
import csv, re, os, glob, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
st = [l for l in list(csv.reader(open(W + '/input/STATUS.tsv'), delimiter='\t'))[1:] if l[3] == 'residue-next']
plan = {(p[0], p[2][:150]): p for p in list(csv.reader(open(W + '/work/rn3/PLAN.tsv'), delimiter='\t'))[1:]}
res = collections.defaultdict(list)
for l in list(csv.reader(open(W + '/work/rn3/RESIDUE.tsv'), delimiter='\t'))[1:]: res[(l[2], l[1][:120])].append(l[3])
pre = {}
for l in open(W + '/work/pre_rn.log'):
    m = re.match(r'^(PASS|FAIL|TOOLCHAIN_ONLY) \S*/([0-9a-f]{8})\.cpp ?(.*)$', l.strip())
    if m: pre[m.group(2)] = (m.group(1), re.sub(r'^\S+:\d+:\d+: ', '', m.group(3))[:140])
inb = {}
for f in glob.glob(W + '/batches/*/rows.txt'):
    for a in open(f).read().split(): inb[a] = os.path.basename(os.path.dirname(f))
EXT = [('non-call reference', 'ADDR shape (address taken): R485-2 allocators piloted in d4; member pointers / thread entries need their own shape'),
       ('overlapping edits', 'edit merge: two rebinds touch one expression (generator: compose nested edits)'),
       ('callee text not B->M', 'callee parser: an unqualified call inside the class body (implicit this) or a call through a macro-free alias'),
       ('spelling not parsed', 'C __stdcall `_x@N` names: parse the clang type as for `@x@N` (gen487 fix pattern)'),
       ('row has no header comment block', 'insertion point: put the declaration after the first #include instead of line 1'),
       ('stand-in declaration shares its line', 'split the shared line (NF485 c2 hand pattern)')]
PORT = ['not demangled', 'template', 'special member', 'vftable', 'stand-in declaration not in the row file', 'inline model', 'stand-in has a body',
        'unknown to the row', 'nested', 'included header', 'return type', 'parameter', 'PDB member is', 'clang errors', 'R481-1', 'macro expansion',
        'class ', 'modelled in the row']
out = [('caller', 'target', 'caller_spelling', 'class', 'family', 'reason')]
for c, t, sp, s, note in st:
    k = (c, sp[:150])
    if c in inb and k in plan: out.append((c, t, sp, 'BATCH', plan[k][1], 'in NF487 batch ' + inb[c])); continue
    if k in plan:
        pr = pre.get(c, ('?', ''))
        if pr[0] == 'PASS': out.append((c, t, sp, 'HELD', plan[k][1], 'generated and prechecked; held (NF485 c1 hold 008c6b20: NF484 lock on 0077cd50, float line)')); continue
        out.append((c, t, sp, 'PORT', 'precheck', 'generated, precheck fails: ' + pr[1])); continue
    why = next((v[0] for (a, s_), v in res.items() if a == c and s_[:110] == sp[:110]), 'not located by gen487')
    cls, fam = 'RESEARCH', why[:60]
    for key, txt in EXT:
        if key in why: cls, fam = 'EXT', key; why = why + ' | ' + txt; break
    else:
        for key in PORT:
            if key in why: cls, fam = 'PORT', key; break
    out.append((c, t, sp, cls, fam, why[:300]))
open(W + '/TRIAGE.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
print(collections.Counter((x[3], x[4]) for x in out[1:]).most_common())
print(collections.Counter(x[3] for x in out[1:]))
