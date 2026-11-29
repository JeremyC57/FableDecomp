#!/usr/bin/env python3
"""triage480.py <gen prefix> [<gen prefix>...]: bucket every NF483 ENTRIES line by generator outcome -> TRIAGE.tsv + work/triage_counts.txt.
Columns: caller, kind, target, outcome, reason, wrong (full), pdb (full). Outcomes (first match wins, over the given generator runs in order):
  generated   the row's plan has this (row, wrong, target) rebind;
  residue     the generator's residue line for (row, wrong) with its reason;
  unlocated   libclang (ast438) finds no main-file reference to the wrong spelling in the row (macro / header / template / data use);
  ast_error   the row's HEAD source did not parse; unresolved: the 160-char ENTRIES prefix matches 2 table spellings."""
import sys, os, json, csv, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
pres = sys.argv[1:]
cen = {}; kind = {}
for l in open(A + '/work/census_kind.tsv'):
    a, t, s, P, n, k = l.rstrip('\n').split('\t'); cen[(a, t, s)] = P; kind[(a, t, s)] = k
ast = {}
for l in open(A + '/work/ast.jsonl'):
    j = json.loads(l); ast[j['row']] = j
plan = {}; res = {}
for p in pres:
    if os.path.exists(p + '_PLAN.tsv'):
        for l in open(p + '_PLAN.tsv'):
            a, m, s, P, t = l.rstrip('\n').split('\t'); plan.setdefault((a, t, s), (p, m))
    if os.path.exists(p + '_RESIDUE.tsv'):
        for r in list(csv.reader(open(p + '_RESIDUE.tsv'), delimiter='\t'))[1:]:
            t, s, a, why = r[:4]; res.setdefault((a, s), why)
out = []
for (a, t, s), P in sorted(cen.items()):
    j = ast.get(a)
    if (a, t, s) in plan: o, why = 'generated', '%s %s' % plan[(a, t, s)]
    elif (a, s) in res: o, why = 'residue', res[(a, s)]
    elif j is None or 'err' in j: o, why = 'ast_error', (j or {}).get('err', 'row not parsed')
    elif not any(h['sym'] == s for h in j['hits']): o, why = 'unlocated', 'no main-file reference to the wrong spelling under libclang' + (' (row has HEAD parse errors)' if j.get('errs') else '')
    else: o, why = 'residue', 'located but no generator line (row dropped with another symbol)'
    out.append((a, kind[(a, t, s)], t, o, why, s, P))
for l in open(A + '/work/entries_unresolved.tsv'):
    x = l.rstrip('\n').split('\t'); out.append((x[0], x[5], x[1], 'unresolved', 'ENTRIES 160-char prefix matches two non-PDB spellings at the target', x[2], x[3]))
with open(A + '/TRIAGE.tsv', 'w') as f:
    f.write('caller\tkind\ttarget\toutcome\treason\twrong\tpdb\n'); f.write(''.join('\t'.join(x) + '\n' for x in out))
c = collections.Counter((x[3], x[4].split('(')[0].split(':')[0].strip()[:70]) for x in out)
ck = collections.Counter((x[1], x[3]) for x in out)
txt = 'lines %d\n' % len(out) + ''.join('%5d %s | %s\n' % (v, k[0], k[1]) for k, v in c.most_common()) + '\nby kind x outcome\n' + ''.join('%5d %s %s\n' % (v, k[0], k[1]) for k, v in sorted(ck.items()))
open(A + '/work/triage_counts.txt', 'w').write(txt); print(txt)
