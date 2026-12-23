#!/usr/bin/env python3
"""assign.py: one editor of account A per row and per header, over the ready edits of RS2 to RS6. Run from the repo root.
Writes editors/ROWS.tsv (row, editor, lists that edit it, claim, changed) and editors/HEADERS.tsv. A row of several lists goes whole to the first of: calls (RS5, POINTER_REFERENCE.tsv),
tables (RS2), copies (RS4), copies (RS3), calls (RS6); its editor carries the edits of all lists. claim: newest claim of B or C (then no editor may touch it).
NE4: held by the sound editor of A (its file is the argument).
changed: 'yes' if the file differs from the snapshot of the list (ef54e71a97; RS4: 83b8c40e2a), so a whole file must not be copied over it."""
import sys, re, os, glob, collections, subprocess, gzip, csv
R = 'rebuild/candidates/manual/naming/link_first/name_risk/research/'
rows = collections.defaultdict(set); hdr = collections.defaultdict(set)
def add(path, tag):
    q = re.search(r'([0-9a-f]{8})(?:_test)?\.cpp$', path)
    if q: rows[q[1]].add(tag)
    elif path.endswith('.h'): hdr[path[path.find('rebuild/include'):]].add(tag)
def patch(f, tag):
    for p in re.findall(r'^\+\+\+ (?:b/)?(\S+)', open(f, errors='replace').read(), re.M): add(p, tag)
for f in glob.glob(R + 'RS2/rows/*.cpp'): add(f, 'RS2')
for l in csv.reader(open(R + 'RS2/EDITS.tsv', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
    if l[1] == 'auto_header': add(l[2], 'RS2')
for f in glob.glob(R + 'RS3/diffs/*.diff'): patch(f, 'RS3')
for l in csv.reader(open(R + 'RS3/EDITS.tsv', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
    if l[1].startswith('auto') and l[0] not in ('0_early', 'NE4') and re.fullmatch('[0-9a-f]{8}', l[2]): rows[l[2]].add('RS3')
for l in csv.reader(open(R + 'RS4/EDITS.tsv', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
    if l[1].startswith('auto') and l[0] in ('HOME', 'COPY', 'HOME_SAME', 'HOME_EQUAL'): add(l[2], 'RS4' if l[0] != 'HOME_EQUAL' else 'RS4equal')
for f in glob.glob(R + 'RS5/patches/*.diff'): patch(f, 'RS5')
for f in glob.glob(R + 'RS5/rows/*.cpp') + glob.glob(R + 'RS5/thin/*.cpp'): add(f, 'RS5')
for l in open(R + 'POINTER_REFERENCE.tsv').read().split('\n')[1:]:
    if l: rows[l.split('\t')[0]].add('PTRREF')
for f in glob.glob(R + 'RS6/groups/*/*.patch'): patch(f, 'RS6:' + f.split('/')[-2])
CL = collections.OrderedDict()
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv', errors='replace'):
    f = l.rstrip('\n').split('\t')
    if len(f) < 5: continue
    for a in re.findall(r'(?<![0-9A-Za-z_])(?:0x)?([0-9a-fA-F]{8})(?![0-9A-Za-z_])', f[2]): CL[a.lower()] = (f[1], f[4], f[5] if len(f) > 5 else '')
    for h in re.findall(r'[\w./]+\.h\b', f[2]): CL[os.path.basename(h).lower()] = (f[1], f[4], f[5] if len(f) > 5 else '')
NE4 = set(re.findall(r'\b[0-9a-f]{8}\b', open(sys.argv[1]).read())) if len(sys.argv) > 1 else set()   # rows of the sound editor (p7_inflight/NE3.txt)
def claim(k):
    c = CL.get(k)
    if k in NE4 or '00c08000' <= k < '00c40000' and len(k) == 8 or c and c[0] == 'A' and c[2].startswith('NE3_') and c[1] == 'claimed': return 'NE4'
    return c[0] if c and c[0] in 'BC' and c[1] not in ('done', 'released', 'terminal') else ''
def changed(base): return set(subprocess.run(['git', 'diff', '--name-only', base, 'HEAD', '--', 'rebuild/src', 'rebuild/include'], capture_output=True, text=True, check=True).stdout.split('\n'))
new, old = changed('ef54e71a97'), changed('83b8c40e2a')
def rowset(s): return {q[1] for x in s for q in [re.search(r'([0-9a-f]{8})\.cpp$', x)] if q}
rn, ro = rowset(new), rowset(old)
def editor(t):
    b = {x.split(':')[0] for x in t}
    for k, e in (('RS5', 'calls'), ('PTRREF', 'calls'), ('RS2', 'tables'), ('RS4', 'copies'), ('RS3', 'copies'), ('RS6', 'calls'), ('RS4equal', 'copies')):
        if k in b: return e
os.makedirs(R + 'editors', exist_ok=True)
C = collections.Counter()
with open(R + 'editors/ROWS.tsv', 'w') as o:
    o.write('row\teditor\tlists\tclaim\tchanged\n')
    for a in sorted(rows):
        t = rows[a]; e = editor(t); c = claim(a); g = 'yes' if a in (ro if any(x.startswith('RS4') for x in t) else rn) else ''
        o.write('\t'.join((a, e, ' '.join(sorted(t)), c, g)) + '\n'); C[(e, 'held by ' + c if c else 'free')] += 1; C[('several lists', '')] += len({x.split(':')[0] for x in t}) > 1; C[('changed', '')] += g == 'yes'
with open(R + 'editors/HEADERS.tsv', 'w') as o:
    o.write('header\teditor\tlists\tclaim\tchanged\n')
    for h in sorted(hdr):
        t = hdr[h]; b = {x.split(':')[0] for x in t}; e = 'tables' if 'RS2' in b else 'copies' if b & {'RS3', 'RS4'} else 'calls'; c = claim(os.path.basename(h).lower())
        o.write('\t'.join((h, e, ' '.join(sorted(t)), c, 'yes' if h in new else '')) + '\n'); C[('header ' + e, 'held by ' + c if c else 'free')] += 1; C[('header in several lists', '')] += len(b) > 1
for k, v in sorted(C.items()): print(v, *k)
