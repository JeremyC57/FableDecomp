#!/usr/bin/env python3
"""fresh.py KITDIR : FILES.tsv column 6 (HEAD sha1) against origin/FullDecomp as fetched in $W (FETCH_HEAD / HEAD)."""
import sys, os, subprocess, hashlib
K = sys.argv[1]; W = os.environ['W']; stale = 0
for l in open(K + '/FILES.tsv').read().splitlines()[1:]:
    q = l.split('\t'); p, h6 = q[0], (q[5] if len(q) > 5 else '')
    r = subprocess.run(['git', '-C', W, 'show', 'HEAD:' + p], capture_output=True)
    cur = hashlib.sha1(r.stdout).hexdigest() if r.returncode == 0 else ''
    if cur != h6: stale += 1; print('STALE', p, h6, cur)
print('stale', stale, 'at', subprocess.run(['git', '-C', W, 'rev-parse', '--short=10', 'HEAD'], capture_output=True, text=True).stdout.strip())
