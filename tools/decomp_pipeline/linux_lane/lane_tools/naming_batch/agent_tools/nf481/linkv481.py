#!/usr/bin/env python3
"""linkv481.py <batch>: verdict over linkgate438's evidence/link.txt with the NF302 Q2 allowance. PASS when duplicates do not grow, no old
name is left in the new set (defined or unresolved) except where another batch row that does not rename it still binds it, and every
NEW_UNRESOLVED name is the rename of an old name that was already UNRESOLVED at HEAD (unresolved before and after: the definer is a data
address with no row, or a target self row not compiled / locked by another agent). Writes evidence/linkverdict.txt."""
import sys, os, re, csv
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = W + '/batches/' + b
lk = open(B + '/evidence/link.txt').read(); h, rest = lk.split('## new set'); n = rest.split('## diff')[0]
ren = [r for r in csv.reader(open(B + '/renames.tsv'), delimiter='\t') if r]
old2new = {}
for r in ren: old2new.setdefault(r[1], set()).add(r[2])
hu = set(re.findall(r'^UNRESOLVED \d+ (\S+)', h, re.M)); nu = set(re.findall(r'^UNRESOLVED \d+ (\S+)', n, re.M))
nd = set(re.findall(r'^DEFINED (\S+) in', n, re.M)); d = [int(x) for x in re.findall(r'^duplicates (\d+)', lk, re.M)]
newu = nu - hu; bad = []
for s in sorted(newu):
    if not any(s in v and o in hu for o, v in old2new.items()): bad.append('NEW_UNRESOLVED not from an unresolved old name: ' + s)
import glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
def binders(o):   # rows whose NEW object still names o (the exception in the docstring, implemented in round 2)
    out = set()
    for a in open(B + '/rows.txt').read().split():
        og = glob.glob('%s/work/wd_%sn/*/*/%s/%s.obj' % (W, b, a, a))
        if og and ({'UND ' + o, 'DEF ' + o} & nf.ext_syms(og[0])): out.add(a)
    return out
for o in old2new:
    if o in nu or o in nd:
        by = binders(o); renamers = {r[0] for r in ren if r[1] == o}
        if by and not (by & renamers): continue   # still bound only by batch rows that do not rename it: the table line stays
        bad.append('old name still in the new set: %s (bound by %s)' % (o, ','.join(sorted(by)) or '?'))
if d[1] > d[0]: bad.append('duplicates %d -> %d' % (d[0], d[1]))
left = sorted(s for s in hu - set(old2new) if s not in nu)
if left: bad.append('a reference HEAD left unresolved is now resolved?? ' + ' '.join(left[:3]))
gone_res = sorted(s for s in (set(re.findall(r'^DEFINED (\S+) in', h, re.M)) - nd) if s not in old2new)
v = 'PASS' if not bad else 'FAIL'
txt = '%s: duplicates %d -> %d; new unresolved %d (all renames of HEAD-unresolved old names: %s); new names defined %d; %s%s\n' % (
    b, d[0], d[1], len(newu), 'yes' if not [x for x in bad if x.startswith('NEW_')] else 'no', len(nd & {x for v_ in old2new.values() for x in v_}), v,
    ''.join('\n  ' + x for x in bad))
open(B + '/evidence/linkverdict.txt', 'w').write(txt); print(txt.strip())
