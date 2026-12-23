"""tests.py DIR [addr...] (W, S set): runs the worktree's behaviour test of every row of DIR/plan.txt as the gate does; objects DIR/<addr>.n.obj from quick.sh"""
import os, re, subprocess, sys
from pathlib import Path
W = os.environ['W']; os.chdir(W); sys.path[:0] = [W + '/tools/decomp_pipeline']; a_ = sys.argv; sys.argv = ['x']; import verify_and_land as V; sys.argv = a_
D = Path(sys.argv[1]); (D / 'w').mkdir(exist_ok=True); ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); e = V.env(); bad = 0
for l in open(D / 'plan.txt'):
    a = l.split('\t')[0]
    if sys.argv[2:] and a not in sys.argv[2:]: continue
    b = ps[ps.index("Address = '%s'" % a):]; b = b[:b.index('    }')]; g = lambda k: re.search(r"\b%s = '([^']*)'" % k, b)[1]
    r = V.behaviour_of(open('rebuild/tests/' + g('TestSource')).read(), a, g('PassPattern'), D / 'w', e, D / (a + '.n.obj')); print(a, r, flush=True); bad += r != 'PASS'
print(bad, 'not PASS')
