#!/usr/bin/env python3
"""vtaccept.py: reads tmp/vtg/<row>.txt (vtgate2 on the proven rows), runs vtgate2 a second time with the renames of tmp/RENAMES.tsv as bindings (VTG_EXTRA), and writes
VT_ACCEPT_LINES.tsv: row, table, slot, retail function, name the class gives the slot (PDB), landed name now, the edit that settles it. A line without such an edit is printed: it needs work."""
import csv, glob, os, re, subprocess, sys, collections
S = os.environ['S']; R = S + '/research/C5'; W = os.environ['FABLE_ROOT']; X = R + '/tmp/VTG_EXTRA.tsv'
REN = {}
for r in csv.DictReader(open(R + '/tmp/RENAMES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): REN[r['address']] = (r['old'], r['new'], r['held'], r['verdict'])
open(X, 'w').write(''.join('%s\t%s\n' % (a, n) for a, v in REN.items() for n in v[1].split()))
B = re.compile(r'^  (\d+) BAD (\w{8}) (\S+) want (.*)$'); out = []; odd = []; c = collections.Counter()
for f in sorted(glob.glob(R + '/tmp/vtg/*.txt')):
    a = os.path.basename(f)[:-4]; o = R + '/tmp/vtg/%s.obj' % a; tb = ''
    if 'GATE2 OK' in open(f).read(): c['GATE2 OK'] += 1; continue
    t2 = subprocess.run(['nice', '-n', '15', sys.executable, W + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py', o], capture_output=True, text=True, env=dict(os.environ, W=W, VTG_EXTRA=X)).stdout
    open(R + '/tmp/vtg/%s.renamed' % a, 'w').write(t2); left = {(m[2], m[3]) for m in map(B.match, t2.split('\n')) if m}; first = open(f).read(); c[(first.strip().split('\n')[-1], 'after the renames ' + t2.strip().split('\n')[-1])] += 1
    H = R + '/tmp/vtg/%s.head' % a; hd = {(m[2], m[3]) for m in map(B.match, open(H).read().split('\n')) if m} if os.path.exists(H) else set(); hl = set(open(H).read().split('\n')) if os.path.exists(H) else set()
    for l in first.split('\n'):
        m = re.match(r'\S+\.obj (\?\?_7\S+) (.*)', l)
        if m:
            tb = m[1]
            if 'BAD' not in m[2] and 'OK' not in m[2]: odd.append((a, l[:220]))
        m = B.match(l)
        if m:
            n = REN.get(m[2]); e = 'rename 0x%s: EDITS.tsv%s' % (m[2].upper(), ' (row held by %s)' % n[2] if n[2] else '') if n and (m[2], m[3]) not in left else 'engine/%s.h: no override of GetDebugName (retail slot 1 is CShaderBase\'s; only the debug PDB FableWin has one)' % tb[4:].split('@')[0] if m[2] == '00987cf0' else ''
            head = 'HEAD too' if (m[2], m[3]) in hd else 'new'
            out.append((a, tb, m[1], m[2], m[3], m[4], head, e)); e or odd.append((a, tb + ' ' + l[:260]))
        elif ' BAD ' in l and not l.startswith(a) and l not in hl: odd.append((a, tb + ' ' + l[:260]))
        elif ' BAD ' in l and not l.startswith(a): c['pick-any copy BAD at HEAD too'] += 1
open(R + '/VT_ACCEPT_LINES.tsv', 'w').write('row\ttable\tslot\tretail_function\tclass_name_in_slot\tlanded_name_now\tat_HEAD\tsettled_by\n' + ''.join('\t'.join(x) + '\n' for x in out))
for k, v in c.items(): print(v, k)
print('lines', len(out), 'rows', len({x[0] for x in out}), 'functions to rename', len({x[3] for x in out}), 'without an edit', len({x[:2] for x in odd})); [print(*x) for x in odd[:60]]
