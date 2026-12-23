#!/usr/bin/env python3
"""declane.py DECISIONS.tsv : rewrite each line's lane to the one decisions_check assigns, then run the check."""
import sys, os, subprocess, re
p = sys.argv[1]; W = os.environ['W']; ck = W + '/rebuild/candidates/manual/naming/plan5/tools/decisions_check.py'
r = subprocess.run(['python3', ck, '--pending', p], capture_output=True, text=True, cwd=W).stdout
fix = {m.group(1): m.group(2) for m in re.finditer(r'FAIL\tLANE\t(\w+)\tassigned to (\w+),', r)}
L = open(p).read().splitlines(); out = [L[0]]
for l in L[1:]:
    q = l.split('\t')
    if q[0] in fix: q[4] = fix[q[0]]
    out.append('\t'.join(q))
open(p, 'w').write('\n'.join(out) + '\n')
print(subprocess.run(['python3', ck, '--pending', p], capture_output=True, text=True, cwd=W).stdout.strip().splitlines()[-1])
