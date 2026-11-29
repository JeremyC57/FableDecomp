#!/usr/bin/env python3
"""errscan486.py <gen> : step 3 blocker census. For every row of work/port_<gen>.tsv that is not LAYOUT_OK / EMPTY_MODEL_OK, recompile its last
generated probe (work/port_tmp/<a>_new_probe.cpp, else <a>_new.cpp) with clang -fsyntax-only -ferror-limit=0 (same flags as port484) and
classify EVERY error: MISSING_MEMBER C::m (no member named m in C), ACCESS C::m (private / protected member), CHAIN C (redefinition: the row's
local duplicate of a header class), INCOMPLETE C, MISSING_TYPE C::T, UNDECL x, OTHER. -> work/blockers_<gen>.tsv (address verdict needs) and
work/blockers_<gen>_rank.tsv: per header class, rows whose every blocker is a MISSING_MEMBER of that one class (unblocked by add-only member
declarations in its header), rows where it is one of several blockers, and the members wanted with row counts."""
import sys, os, re, subprocess, collections, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'; S = str(nf.S); g = sys.argv[1]; T = A + '/work/port_tmp/'
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-ferror-limit=0', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled',
      '-isystem', S + '/wine/vc71/include']
rows = {}
for l in open(A + '/work/port_%s.tsv' % g):
    q = l.rstrip('\n').split('\t'); rows[q[0]] = q
PAT = [('MISSING_MEMBER', r"no member named '(\w+)' in '([\w:<>, ]+)'", lambda m: '%s::%s' % (m.group(2), m.group(1))),
       ('ACCESS', r"'(\w+)' is a (?:private|protected) member of '([\w:<>, ]+)'", lambda m: '%s::%s' % (m.group(2), m.group(1))),
       ('CHAIN', r"redefinition of '([\w:<>, ]+)'", lambda m: m.group(1)),
       ('INCOMPLETE', r"incomplete type '([\w:<>, ]+)'", lambda m: m.group(1)),
       ('MISSING_TYPE', r"no type named '(\w+)' in '([\w:<>, ]+)'", lambda m: '%s::%s' % (m.group(2), m.group(1))),
       ('UNDECL', r"use of undeclared identifier '(\w+)'", lambda m: m.group(1))]
out = []; need = {}
for a, q in rows.items():
    if q[1] in ('LAYOUT_OK', 'EMPTY_MODEL_OK'): continue
    f = T + a + '_new_probe.cpp'
    if not os.path.exists(f): f = T + a + '_new.cpp'
    if not os.path.exists(f): out.append([a, q[1], 'NO_PROBE ' + q[2][:150]]); need[a] = {('GEN', q[2][:80])}; continue
    p = subprocess.run(CL + [f], capture_output=True, text=True, timeout=300)
    ns = set()
    for l in p.stderr.splitlines():
        if ' error: ' not in l: continue
        msg = l.split(' error: ', 1)[1]
        for k, pat, fn in PAT:
            m = re.search(pat, msg)
            if m: ns.add((k, fn(m))); break
        else:
            if 'fable_static_assert' in msg or 'negative size' in msg: ns.add(('ASSERT', '-'))
            else: ns.add(('OTHER', re.sub(r"'[^']*'", "'_'", msg)[:70]))
    if not ns: ns = {('NO_ERROR_' + q[1], q[2][:80])}
    need[a] = ns; out.append([a, q[1], '; '.join('%s %s' % x for x in sorted(ns))])
open(A + '/work/blockers_%s.tsv' % g, 'w').write('address\tverdict\tneeds\n' + '\n'.join('\t'.join(x) for x in out) + '\n')
H = os.listdir(R + '/rebuild/include/engine')
def hdr(c):
    h = c.replace('::', '_') + '.h'
    return h if h in H else ''
sole = collections.Counter(); part = collections.Counter(); mem = collections.defaultdict(collections.Counter); kinds = collections.Counter()
for a, ns in need.items():
    for k, x in ns: kinds[k] += 1
    mm = {x.rsplit('::', 1)[0] for k, x in ns if k == 'MISSING_MEMBER'}
    for k, x in ns:
        if k == 'MISSING_MEMBER': mem[x.rsplit('::', 1)[0]][x.rsplit('::', 1)[1]] += 1
    if mm and all(k == 'MISSING_MEMBER' for k, x in ns) and len(mm) == 1: sole[next(iter(mm))] += 1
    for c in mm: part[c] += 1
rk = sorted(part, key=lambda c: (-sole[c], -part[c]))
open(A + '/work/blockers_%s_rank.tsv' % g, 'w').write('class\theader\trows_sole\trows_any\tmembers_wanted\n' + '\n'.join(
    '%s\t%s\t%d\t%d\t%s' % (c, hdr(c) or 'NO_HEADER', sole[c], part[c], ','.join('%s:%d' % kv for kv in mem[c].most_common())) for c in rk) + '\n')
print('rows', len(need), 'kinds', dict(kinds)); print(open(A + '/work/blockers_%s_rank.tsv' % g).read()[:3000])
