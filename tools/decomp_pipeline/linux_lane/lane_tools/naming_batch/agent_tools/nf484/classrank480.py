#!/usr/bin/env python3
"""classrank480.py: group every port-blocked line (NF480 STATUS skipped-port / re-scope residue / not located, plus the coordinator's
COORD_NEXT_ROUND.tsv) by the PDB class of its PDB spelling (llvm-undname; for ??_7 the vftable's class, for a member its scope), add each
class's rtti_identified addresses from the tracker OPEN.tsv, note whether engine/<Class>.h exists, and rank by lines then addresses.
-> work/CLASS_RANK.tsv (class, lines, my_lines, coord_lines, targets, rtti_identified, header, sample)."""
import csv, re, subprocess, collections, os
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; csv.field_size_limit(10**9)
tri = {(r['caller'], r['target']): r for r in csv.DictReader(open(A + '/TRIAGE.tsv'), delimiter='\t')}
lines = []
for r in csv.DictReader(open(A + '/STATUS.tsv'), delimiter='\t'):
    d = r['detail']
    if r['status'] == 'skipped-port' or d.startswith('re-scope') or d.startswith('not located'):
        t = tri.get((r['caller'], r['target']))
        if t: lines.append(('NF480', r['caller'], r['target'], t['pdb']))
for l in open(A + '/COORD_NEXT_ROUND.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 3 and q[2].startswith('?'): lines.append(('COORD', q[0], '', q[2]))
syms = sorted({x[3] for x in lines})
out = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True).stdout
D = {}
for b in out.strip().split('\n\n'):
    k = b.split('\n')
    if len(k) >= 2: D[k[0]] = k[1]
def klass(s):
    d = D.get(s, '')
    m = re.search(r"const (\S+)::`vftable'", d)
    if m: return m.group(1)
    d = re.sub(r'^(public|protected|private): ', '', d); d = re.sub(r'^(virtual|static) ', '', d)
    m = re.search(r'(?:__thiscall|__cdecl|__stdcall|__fastcall) ((?:[\w<>, *&]+::)+)[~\w<>=!+\-*/\[\]() ]+\(', d)
    if m: return m.group(1).rstrip(':')
    return '?'
op = list(csv.DictReader(open(A + '/tracker_head/OPEN.tsv'), delimiter='\t'))
rtti = collections.Counter()
for r in op:
    if r['status'] == 'rtti_identified':
        m = re.search(r'::(\w+)::|^(\w+)::', r.get('catalog', '')); 
        c = r.get('klass') or ''
        if c: rtti[c] += 1
g = collections.defaultdict(list)
for x in lines: g[klass(x[3])].append(x)
rows = []
for c, L in g.items():
    leaf = c.split('::')[-1].split('<')[0]
    rows.append((c, len(L), sum(1 for x in L if x[0] == 'NF480'), sum(1 for x in L if x[0] == 'COORD'), len({x[2] for x in L if x[2]}), rtti.get(leaf, 0) + rtti.get(c, 0),
                 'y' if any(os.path.exists(R + '/rebuild/include/engine/%s.h' % h) for h in (leaf, c.split('<')[0].replace('::', '_'))) else 'n', L[0][3][:90]))
rows.sort(key=lambda r: (-r[1], -r[5]))
open(A + '/work/CLASS_RANK.tsv', 'w').write('class\tlines\tmy_lines\tcoord_lines\ttargets\trtti_identified\theader\tsample\n' + ''.join('\t'.join(map(str, r)) + '\n' for r in rows))
print(len(lines), 'lines', len(rows), 'classes'); [print('\t'.join(map(str, r))[:170]) for r in rows[:25]]
