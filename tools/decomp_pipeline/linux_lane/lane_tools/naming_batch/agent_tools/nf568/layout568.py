#!/usr/bin/env python3
"""layout568.py <batch>: the R484-1 layout gate substitute (laymove548 is lost with the old scratchpad). clang -fdump-record-layouts
(i686-pc-windows-msvc, MS compatibility 13.10, the lane's precheck flags; the row's /Gr etc. do not change layout) on the HEAD source
(orig/rows/<a>.cpp) and the new source (rows/<a>.cpp); every record dumped in both is compared field by field (name, offset, size);
records only on one side are listed. Writes batches/<b>/evidence/layout/<a>.txt and LAYOUT.tsv: SAME / DIFF / ONE_SIDED per record."""
import sys, os, re, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; S = os.environ['S']
b = sys.argv[1]; B = W + '/batches/' + b; E = B + '/evidence/layout'; os.makedirs(E, exist_ok=True)
def dump(f):
    cmd = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
           '-fsyntax-only', '-w', '-Wno-address-of-temporary', '-ferror-limit=50', '-Xclang', '-fdump-record-layouts-complete',
           '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include', f]
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=300)
    recs = {}; cur = None
    for l in r.stdout.splitlines():
        m = re.match(r'^\s*0 \| (class|struct|union) (.+)$', l)
        if m and l.startswith('         0 |'): cur = m.group(2).strip(); recs.setdefault(cur, []); recs[cur] = []; continue
        if cur is not None:
            if l.startswith('*** Dumping') or l.strip() == '': cur = None if l.startswith('*** Dumping') else cur; continue
            recs[cur].append(re.sub(r'\s+', ' ', l.strip()))
    errs = [l for l in r.stderr.splitlines() if ' error' in l]
    return recs, errs
out = []
for a in open(B + '/rows.txt').read().split():
    h, he = dump(B + '/orig/rows/%s.cpp' % a); n, ne = dump(B + '/rows/%s.cpp' % a)
    lines = []
    for k in sorted(set(h) | set(n)):
        if k not in h or k not in n: lines.append('ONE_SIDED\t%s\t%s' % (k, 'new' if k in n else 'head')); continue
        lines.append('%s\t%s' % ('SAME' if h[k] == n[k] else 'DIFF', k))
    open('%s/%s.txt' % (E, a), 'w').write('\n'.join(lines) + '\n' + ''.join('# head err %s\n' % x for x in he[:5]) + ''.join('# new err %s\n' % x for x in ne[:5]))
    c = {x: sum(1 for l in lines if l.startswith(x)) for x in ('SAME', 'DIFF', 'ONE_SIDED')}
    out.append('%s\tSAME=%d\tDIFF=%d\tONE_SIDED=%d\terrs H=%d N=%d' % (a, c['SAME'], c['DIFF'], c['ONE_SIDED'], len(he), len(ne)))
open(E + '/LAYOUT.tsv', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
