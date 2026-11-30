#!/usr/bin/env python3
"""thin506.py <b> <self:definer:new_leaf>... (NF506 item 3, R505-4 / R496-1): each listed self becomes an Option S THIN row of the landed
row (its definer) whose TU already defines the self's PDB name as an out-of-line copy (FABLE_FORCEINLINE / same-TU helper): the thin text
is the self's description line, `// Leaf: <new_leaf>`, the Option S note and `#include "../src/compiled/<definer Source>"`; no code of
its own. The self keeps its landed standalone test. Writes batches/<b>/{rows,orig/rows,orig/tests,tests,evidence,head}, rows.txt,
THIN.tsv, renames.tsv / selfren.tsv (old self -> new leaf), UNITS.tsv_in (definer unit), route.txt. No compile."""
import os, re, sys, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; R = '/home/user/FableDecomp'
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence', 'head'): os.makedirs(B + '/' + d, exist_ok=True)
SELF = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) > 1: SELF[f[0]] = f[1]
rows, thin, ren, sren, units = [], [], [], [], []
for spec in sys.argv[2:]:
    a, d, new = spec.split(':', 2)
    src = nf.src_of(a); s = open(src, encoding='utf-8').read(); dsrc = nf.field(d, 'Source')
    dtext = open(R + '/rebuild/src/compiled/' + dsrc, encoding='utf-8').read()
    assert not re.search(r'#\s*include\s*"(?:\.\./)+src/compiled/', re.sub(r'//[^\n]*', '', dtext)), 'definer is itself thin'
    shutil.copy(src, B + '/orig/rows/%s.cpp' % a); t = nf.test_of(a)
    if t and os.path.exists(t): shutil.copy(t, B + '/orig/tests/%s_test.cpp' % a)
    old = SELF.get(a, ''); first = s.splitlines()[0]
    txt = (first + '\n'
           '// Leaf: %s\n'
           '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, the out-of-line copy of this member; same retail object as 0x%s (Ego_r object list).\n'
           '// TU (Option S, owner 0x%s; NF506 item 3, R505-4 / R496-1): the owner row\'s translation unit already defines this member\'s PDB\n'
           '//   spelling (%s) as a pick-any out-of-line copy whose bytes equal retail here (pk EQ, NF505 F2); a second strong\n'
           '//   definition under the same name in this row\'s own TU would be a link duplicate (LNK4006), so this row is a thin member that\n'
           '//   includes the owner below with no code of its own. Was the stand-in local model spelling %s.\n'
           '#include "../src/compiled/%s"\n') % (new, a.upper(), d.upper(), d.upper(), new, old, dsrc)
    open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(txt)
    rows.append(a); thin.append((d, a, old, new)); ren.append((a, old, new, a)); sren.append((a, old, new)); units.append((a, a))
open(B + '/rows.txt', 'w').write(''.join(x + '\n' for x in rows))
open(B + '/THIN.tsv', 'w').write('owner\tthin\told_self\tnew_leaf\n' + ''.join('\t'.join(x) + '\n' for x in thin))
open(B + '/renames.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in ren))
open(B + '/selfren.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in sren))
open(B + '/UNITS.tsv_in', 'w').write(''.join('\t'.join(x) + '\n' for x in units))
open(B + '/route.txt', 'w').write('NF506 item 3 (R505-4 / R496-1): each self whose PDB name its definer\'s FORCEINLINE copy defines becomes an Option S thin row of that definer')
print('thin506', b, rows)
