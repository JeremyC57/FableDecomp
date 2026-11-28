#!/usr/bin/env python3
"""classrank482.py: merge every port-blocked T1 line of NF480 and NF481 and rank the PDB classes a class-model port would unblock.

Inputs (all under the agent folder):
  input/NF480_STATUS.tsv + NF480_TRIAGE.tsv   NF480 lines with status skipped-port, or a re-scope / not-located residue (classrank480 rule)
  input/COORD_NEXT_ROUND.tsv                  coordinator lines (caller, wrong, pdb, reason); the target is found from OPEN.tsv by pdb
  input/NF481_STATUS.tsv + NF481_TRIAGE.tsv   NF481 lines with status skipped-port
  work/tracker/OPEN.tsv                       a fresh tracker run (naming_status.py --out work/tracker)
A line is dropped as fixed at HEAD when its target is no longer in OPEN.tsv, or the caller no longer appears under the wrong spelling
in the target's spellings column. Lines whose caller is in input/NF481_BATCH_ROWS.txt are kept but marked (stay-off).
The class is the PDB spelling's scope from llvm-undname (for ??_7 the vftable's class).
Outputs: ENTRIES.tsv (caller target caller_spelling pdb_spelling class source), work/CLASS_RANK482.tsv (class lines targets callers
header open_lines_offlimits sample), counts on stdout."""
import csv, re, subprocess, collections, os, sys
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; csv.field_size_limit(10**9)
I = A + '/input/'
def rd(p): return list(csv.DictReader(open(p), delimiter='\t'))
lines = []   # (source, caller, target, wrong, pdb)
tri = {(r['caller'], r['target']): r for r in rd(I + 'NF480_TRIAGE.tsv')}
for r in rd(I + 'NF480_STATUS.tsv'):
    d = r['detail']
    if r['status'] == 'skipped-port' or d.startswith('re-scope') or d.startswith('not located'):
        t = tri.get((r['caller'], r['target']))
        if t: lines.append(('NF480', r['caller'], r['target'], t['wrong'], t['pdb']))
tri1 = {}
for r in rd(I + 'NF481_TRIAGE.tsv'): tri1[(r['caller'], r['target'], r['caller_spelling'])] = r
for r in rd(I + 'NF481_STATUS.tsv'):
    if r['status'] == 'skipped-port':
        t = tri1.get((r['caller'], r['target'], r['caller_spelling']))
        if t: lines.append(('NF481', r['caller'], r['target'], r['caller_spelling'], t['pdb_spelling']))
op = {r['target']: r for r in rd(A + '/work/tracker/OPEN.tsv')}
bypdb = collections.defaultdict(list)
for t, r in op.items(): bypdb[r['pdb_spelling']].append(t)
for l in open(I + 'COORD_NEXT_ROUND.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 3 and q[2].startswith('?'):
        ts = bypdb.get(q[2], [])
        lines.append(('COORD', q[0], ts[0] if len(ts) == 1 else '', q[1], q[2]))
def open_spellings(t):
    r = op.get(t)
    if not r: return None
    D = {}
    for part in r['spellings'].split(' || '):
        m = re.match(r'(.*) \(([^()]*)\)$', part.strip())
        if m: D[m.group(1)] = set(x.strip() for x in m.group(2).split(','))
    return D
def still_open(src, c, t, w):
    if not t: return True
    D = open_spellings(t)
    if D is None: return False
    for s, callers in D.items():
        if (s == w or (len(w) >= 160 and s.startswith(w))) and c in callers: return True
    return False
stay = set(x.strip() for x in open(I + 'NF481_BATCH_ROWS.txt') if x.strip())
syms = sorted({x[4] for x in lines} | {r['pdb_spelling'] for r in op.values() if r['pdb_spelling']})
out = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True).stdout
D = {}
for b in out.strip().split('\n\n'):
    k = b.split('\n')
    if len(k) >= 2: D[k[0]] = k[1]
def split0(q):
    """split a qualified name at depth-0 '::' (angle brackets and parentheses nest)"""
    out, cur, dep, i = [], '', 0, 0
    while i < len(q):
        c = q[i]
        if c in '<(': dep += 1
        elif c in '>)': dep -= 1
        if dep == 0 and q.startswith('::', i): out.append(cur); cur = ''; i += 2; continue
        cur += c; i += 1
    return out + [cur]
def klass(s):
    d = D.get(s, '')
    m = re.search(r"^const (.+)::`vftable'", d)
    if m: return m.group(1)
    d = re.sub(r'^(public|protected|private): ', '', d); d = re.sub(r'^(virtual|static) ', '', d)
    m = re.search(r'(?:__thiscall|__cdecl|__stdcall|__fastcall) (.*)$', d)
    if m:
        q = m.group(1); dep = 0
        for i, c in enumerate(q):   # the name ends at the first depth-0 '(' that is not part of an operator()
            if c == '<': dep += 1
            elif c == '>': dep -= 1
            elif c == '(' and dep == 0 and not q[:i].endswith('operator'): q = q[:i]; break
        p = split0(q)
        return '::'.join(p[:-1]) if len(p) > 1 else '<global>'
    m = re.search(r'^(?:[\w<>,* ]+?) ((?:\S+::)+)\w+$', d)   # data: type scope::name
    if m: return m.group(1).rstrip(':')
    return '<global>' if d else '?'
# control: NF480 / NF481 lines they marked done must drop as fixed at HEAD
ctl = []
for r in rd(I + 'NF480_STATUS.tsv'):
    if r['status'] == 'done':
        t = tri.get((r['caller'], r['target']))
        if t: ctl.append((r['caller'], r['target'], t['wrong']))
for r in rd(I + 'NF481_STATUS.tsv'):
    if r['status'] == 'done': ctl.append((r['caller'], r['target'], r['caller_spelling']))
ctl_open = [c for c in ctl if still_open('', c[0], c[1], c[2])]
print('control: %d done lines, %d still open (must be 0): %s' % (len(ctl), len(ctl_open), ctl_open[:5]))
# stay-off: NF481 batch rows, the standing held rows, Codex RESERVED (pass 28-31), other owners' locks
held = set('00b4d370 00bd3070 00890250 0091c080 0052c7e0 00a254a0 00adc190 00adc250 00adc4e0 00adcb90 00adce60 00be8e60 00bfbd80 00be6090 00bfb590'.split())
P = R + '/rebuild/candidates/manual/pending/'
for d in ('2026-11-22_codex_pass28', '2026-11-25_codex_pass29', '2026-11-27_codex_pass30', '2026-11-28_codex_pass31'):
    f = P + d + '/RESERVED.tsv'
    if os.path.exists(f):
        for l in open(f):
            a = l.split('\t')[0].strip().lower().replace('0x', '')
            if re.match(r'^[0-9a-f]{8}$', a): held.add(a)
LK = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/nflocks/'
for a in os.listdir(LK):
    try: o = open(LK + a + '/owner').read().strip()
    except OSError: continue
    if o not in ('released', 'NF482'): held.add(a.lower())
def stayoff(c, t):
    w = []
    if c in stay: w.append('NF481_batch')
    if c in held: w.append('held/reserved/locked caller')
    if t in held: w.append('held/reserved target')
    return ','.join(w)
seen = set(); ent = []; dropped = 0
for x in lines:
    key = (x[1], x[2], x[3])
    if key in seen: continue
    seen.add(key)
    if not still_open(x[0], x[1], x[2], x[3]): dropped += 1; continue
    ent.append(x + (klass(x[4]),))
# expansion: every other open non-PDB spelling of an entry target (same port, or the address cannot flip)
tg = {x[2] for x in ent if x[2]}; have = {(x[1], x[2], x[3]) for x in ent}; extra = 0
for t in sorted(tg):
    r = op.get(t)
    for sp, callers in (open_spellings(t) or {}).items():
        if sp == r['pdb_spelling']: continue
        for c in sorted(callers):
            if c == 'self' or (c, t, sp) in have: continue
            have.add((c, t, sp)); extra += 1; ent.append(('OPEN', c, t, sp, r['pdb_spelling'], klass(r['pdb_spelling']) if r['pdb_spelling'] in D else '?'))
print('expansion: %d further open spellings of the entry targets' % extra)
with open(A + '/ENTRIES.tsv', 'w') as f:
    f.write('caller\ttarget\tcaller_spelling\tpdb_spelling\tclass\tsource\tstayoff\n')
    for x in sorted(ent, key=lambda e: (e[5], e[1], e[2])):
        f.write('\t'.join([x[1], x[2], x[3], x[4], x[5], x[0], stayoff(x[1], x[2])]) + '\n')
g = collections.defaultdict(list)
for x in ent: g[x[5]].append(x)
rows = []
for c, L in g.items():
    leaf = c.split('::')[-1].split('<')[0]
    hdr = [h for h in (leaf, c.split('<')[0].replace('::', '_')) if os.path.exists(R + '/rebuild/include/engine/%s.h' % h)]
    rows.append((c, len(L), len({x[2] for x in L if x[2]}), len({x[1] for x in L}), hdr[0] if hdr else '-',
                 sum(1 for x in L if stayoff(x[1], x[2])), L[0][4][:90]))
rows.sort(key=lambda r: (-r[1], -r[2]))
open(A + '/work/CLASS_RANK482.tsv', 'w').write('class\tlines\ttargets\tcallers\theader\tstayoff_lines\tsample\n' +
                                               ''.join('\t'.join(map(str, r)) + '\n' for r in rows))
print('lines in', len(lines), 'unique', len(seen), 'fixed at HEAD', dropped, 'open', len(ent), 'classes', len(rows))
print(collections.Counter(x[0] for x in ent))
for r in rows[:40]: print('\t'.join(map(str, r))[:170])
