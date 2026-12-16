#!/usr/bin/env python3
"""recdiff.py BASE_DIR AFTER_DIR [EXPECTED.tsv]: the full naming_status dump diff (P4B_TOOLS_PROC). Each DIR holds a tracker run
(--out DIR --dump-rec DIR.json). Prints every address whose record differs in ANY field (status, tier, fix, spellings, ...), grouped
by the einit row it belongs to when EXPECTED gives one (columns address, from, to, group), then a line diff of every output file
(SUMMARY.md without its commit line). A record whose only change is the `shared name (N addresses)` count of its fix text is
counted apart (derived count). With EXPECTED: exit 1 on any record change outside it or any expected move missing."""
import json, sys, os, re, collections, difflib
b, a = sys.argv[1].rstrip('/'), sys.argv[2].rstrip('/')
B, A = json.load(open(b + '.json')), json.load(open(a + '.json'))
exp = {}
if len(sys.argv) > 3:
    for l in open(sys.argv[3]).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) >= 3: exp[q[0].lower()] = (q[1], q[2], q[3] if len(q) > 3 else '')
ch, cnt = {}, collections.Counter()
SH = re.compile(r'^shared name \(\d+ addresses\)$')
for x in sorted(set(B) | set(A)):
    rb, ra = B.get(x, {}), A.get(x, {})
    if rb == ra: continue
    ks = sorted(k for k in set(rb) | set(ra) if rb.get(k) != ra.get(k))
    # a derived count only: the `shared name (N addresses)` fix text of an unchanged open record, when N changes because other
    # addresses join or leave that shared self spelling (the thin thunks' `_$E2`). Counted and printed, not a record change.
    if ks == ['fix'] and SH.match(rb.get('fix', '')) and SH.match(ra.get('fix', '')): cnt[(rb['fix'], ra['fix'])] += 1; continue
    ch[x] = ks
bad = []
grp = collections.defaultdict(list)
for x, ks in ch.items():
    sb, sa = B.get(x, {}).get('status', '-'), A.get(x, {}).get('status', '-')
    e = exp.get(x)
    if exp and (not e or (e[0], e[1]) != (sb, sa)): bad.append('UNEXPECTED %s %s -> %s fields %s' % (x, sb, sa, ','.join(ks)))
    grp[e[2] if e else '-'].append((x, sb, sa, ks))
for x, e in exp.items():
    if x not in ch: bad.append('MISSING %s %s -> %s' % (x, e[0], e[1]))
for (f0, f1), n in sorted(cnt.items()): print('derived count only (fix text of unchanged open records): %d x %r -> %r' % (n, f0, f1))
print('records changed: %d (status moves %d); expected %d' % (len(ch), sum(1 for x in ch if B.get(x, {}).get('status') != A.get(x, {}).get('status')), len(exp)))
print('group\tmoves\taddresses')
for g, xs in sorted(grp.items()):
    print('%s\t%d\t%s' % (g, sum(1 for x in xs if x[1] != x[2]), ' '.join('%s:%s->%s' % (x[0], x[1], x[2]) for x in xs)))
for g, xs in sorted(grp.items()):
    for x, sb, sa, ks in xs:
        print('REC\t%s\t%s\t%s -> %s\tfields: %s' % (g, x, sb, sa, ','.join(ks)))
print(*bad, sep='\n')
for f in sorted(set(os.listdir(b)) | set(os.listdir(a))):
    lb = open(os.path.join(b, f)).read().splitlines() if os.path.exists(os.path.join(b, f)) else []
    la = open(os.path.join(a, f)).read().splitlines() if os.path.exists(os.path.join(a, f)) else []
    if f == 'SUMMARY.md': lb, la = [l for l in lb if not l.startswith('Commit:')], [l for l in la if not l.startswith('Commit:')]
    d = [l for l in difflib.unified_diff(lb, la, f, f, n=0, lineterm='') if not l.startswith(('---', '+++', '@@'))]
    print('FILE %s: %d lines differ' % (f, len(d)))
    for l in d[:80]: print('  ' + l[:300])
sys.exit(1 if bad else 0)
