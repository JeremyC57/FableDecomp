#!/usr/bin/env python3
"""source_placeholders.py: placeholder identifiers in landed code (PLAN5 phase P ledger).
An identifier is `tracked` when it appears inside a census spelling (a mangled name the tracker
measures), so renaming it moves a tracker record; `untracked` ones (members, slots, local
types, macro names) reach no object symbol and are invisible to the tracker.
Usage: python3 source_placeholders.py OUT.tsv   (run from the repo root)"""
import collections, csv, os, re, sys
csv.field_size_limit(10 ** 9)
PAT = re.compile(r'\b(Unproven[A-Za-z0-9_]*|CUnproven[A-Za-z0-9_]*|CClass_[0-9a-f]{8}|CObject_[0-9a-f]{8}|Virtual[0-9]+_[0-9a-f]+|sub_[0-9a-f]{8}|field_[0-9a-f]+)\b')
big = '\n'.join(r['spelling'] for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv'), delimiter='\t'))
seen = {}
def tracked(m):   # mangled names glue type codes onto names (PAVCFoo@@), so look for `name@`
    if m not in seen: seen[m] = (m + '@') in big
    return seen[m]
per = collections.defaultdict(lambda: [set(), set()])
for root in ('rebuild/src', 'rebuild/include'):
    for dp, _, fs in os.walk(root):
        for f in fs:
            if not f.endswith(('.cpp', '.h', '.c', '.inl')): continue
            p = os.path.join(dp, f)
            for line in open(p, errors='replace'):
                code = line.split('//')[0]
                for m in PAT.findall(code):
                    per[p][0 if tracked(m) else 1].add(m)
tot = collections.Counter(); ids = [set(), set()]
with open(sys.argv[1], 'w') as o:
    o.write('file\ttracked\tuntracked\tuntracked_sample\n')
    for p, (t, u) in sorted(per.items()):
        o.write('%s\t%d\t%d\t%s\n' % (p, len(t), len(u), ','.join(sorted(u)[:6])))
        ids[0] |= t; ids[1] |= u; tot['files'] += 1
print('files', tot['files'], 'distinct tracked', len(ids[0]), 'distinct untracked', len(ids[1]),
      collections.Counter(re.sub(r'[0-9a-f]{6,}$|[0-9]+$', '', x) for x in ids[1]).most_common(12))
