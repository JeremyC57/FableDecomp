#!/usr/bin/env python3
"""recall490.py <batch>: recall control of the self census: each row's own HEAD object (work/wd_<b>h) DEFs the old self and not the new,
its new object (work/wd_<b>n) DEFs the new self and not the old -> batches/<b>/evidence/recall.txt (RECALL_OK n/n or the misses)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); b = sys.argv[1]; B = A + '/batches/' + b
sr = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()}
ok, bad = 0, []
for a in open(B + '/rows.txt').read().split():
    old, new = sr[a][1], sr[a][2]
    oh = '%s/work/wd_%sh/%s/%s/%s/%s.obj' % (A, b, a[:2], a[2:4], a, a); on = oh.replace('wd_%sh' % b, 'wd_%sn' % b)
    if not (os.path.exists(oh) and os.path.exists(on)): bad.append('%s NO_OBJ' % a); continue
    dh = {s[4:] for s in nf.ext_syms(oh) if s.startswith('DEF ')}; dn = {s[4:] for s in nf.ext_syms(on) if s.startswith('DEF ')}
    if old in dh and new not in dh and new in dn and old not in dn: ok += 1
    else: bad.append('%s head old=%s new=%s | new old=%s new=%s' % (a, old in dh, new in dh, old in dn, new in dn))
n = len(open(B + '/rows.txt').read().split())
txt = ('RECALL_OK %d/%d' % (ok, n)) + ''.join('\n' + x for x in bad)
open(B + '/evidence/recall.txt', 'w').write(txt + '\n'); print(txt)
