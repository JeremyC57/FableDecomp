#!/usr/bin/env python3
"""rank486.py: the step-3 header-blocker ranking. Merges work/blockers_gscan*.tsv (per row, every clang blocker of the last generated route-B
probe), and checks each wanted header member C::m against the PDB name sets (Ego_r, FableWin, Ego_d carved: a `?m@<C scopes>@@` prefix; data
members via struct_layouts_egor.tsv member names). Header additions = MISSING_MEMBER whose name is a PDB member of C (add-only candidate);
stand-in names (not in any PDB set) are row-code blockers, never header lines; ACCESS = an existing header line must change (hold).
-> work/HEADER_RANK.tsv (addition, kind, pdb_evidence, rows_sole, rows_any, rows) and work/ROW_BLOCKERS.tsv (address, class of blocker, needs)."""
import os, re, collections, csv, glob
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
names = []
for f in ('egor_pdb_names.tsv', 'fablewin_pdb_names.tsv', 'egod_carved_names.tsv'):
    p = R + '/ghidra_out/' + f
    if os.path.exists(p): names.append(open(p, encoding='utf-8', errors='replace').read())
lay = collections.defaultdict(set)
for l in open(R + '/ghidra_out/struct_layouts_egor.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 5 and not q[0].startswith('@'): lay[q[0]].add(q[4])
def scopes(c): return '@'.join(reversed(c.split('::')))
def pdb(c, m):
    pre = '?%s@%s@@' % (m, scopes(c)); hits = [i for i, t in enumerate(names) if pre in t]
    if hits: return 'fn:' + '+'.join(['egor', 'fwin', 'egod'][i] for i in hits)
    if m in lay.get(c, ()): return 'field:egor_layout'
    return ''
need = {}
for f in sorted(glob.glob(A + '/work/blockers_gscan*.tsv')) + [A + '/work/blockers_gsx.tsv']:
    for l in list(open(f))[1:]:
        a, v, n = l.rstrip('\n').split('\t', 2); need[a] = [x.split(' ', 1) for x in n.split('; ') if x]   # later scans override earlier
add = collections.defaultdict(set); acc = collections.defaultdict(set); cls = {}; rowsum = []
for a, ns in need.items():
    kinds = set()
    for k in ns:
        kk, x = k[0], (k[1] if len(k) > 1 else '')
        if kk in ('MISSING_MEMBER', 'ACCESS'):
            c, m = x.rsplit('::', 1); ev = pdb(c, m)
            if kk == 'ACCESS': acc[x].add(a); kinds.add('ACCESS(header line change)')
            elif ev: add[(x, ev)].add(a); kinds.add('HEADER_ADD' if ('egor' in ev and 'fwin' in ev) or ev.startswith('field') else 'HEADER_ADD_ONE_PDB_SET(not eligible)')
            else: kinds.add('STANDIN_MEMBER(row code)')
        elif kk == 'CHAIN': kinds.add('CHAIN(local duplicate)')
        elif kk == 'INCOMPLETE': kinds.add('INCOMPLETE(row include)')
        elif kk in ('UNDECL', 'MISSING_TYPE', 'OTHER', 'did'): kinds.add('STANDIN_CODE(row code)')
        elif kk.startswith('NO_ERROR') or kk in ('GEN', 'NO_PROBE'): kinds.add('GENERATOR/LAYOUT')
        elif re.match(r'^[A-Z_]+$', kk): kinds.add(kk)
        else: kinds.add('GENERATOR/LAYOUT')
    rowsum.append((a, ','.join(sorted(kinds)), '; '.join(' '.join(k) for k in ns)[:400]))
    cls[a] = kinds
out = ['addition\tkind\tpdb_evidence\trows_sole\trows_any\trows']
for (x, ev), rs in sorted(add.items(), key=lambda kv: -len(kv[1])):
    sole = [a for a in rs if cls[a] <= {'HEADER_ADD', 'HEADER_ADD_ONE_PDB_SET(not eligible)'}]
    out.append('%s\tadd-only member declaration\t%s\t%d\t%d\t%s' % (x, ev, len(sole), len(rs), ','.join(sorted(rs))))
for x, rs in sorted(acc.items(), key=lambda kv: -len(kv[1])):
    out.append('%s\taccess change (existing line: HOLD)\t%s\t%d\t%d\t%s' % (x, pdb(*x.rsplit('::', 1)) or '-', sum(1 for a in rs if cls[a] == {'ACCESS(header line change)'}), len(rs), ','.join(sorted(rs))))
open(A + '/work/HEADER_RANK.tsv', 'w').write('\n'.join(out) + '\n')
open(A + '/work/ROW_BLOCKERS.tsv', 'w').write('address\tblocker_classes\tneeds\n' + '\n'.join('\t'.join(r) for r in rowsum) + '\n')
c = collections.Counter(r[1] for r in rowsum)
print('\n'.join(out[:25])); print(c.most_common(15))
