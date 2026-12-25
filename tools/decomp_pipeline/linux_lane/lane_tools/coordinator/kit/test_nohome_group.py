#!/usr/bin/env python3
"""test_nohome_group.py: nohome_group.py groups only `listed` lines and loses none."""
import os, subprocess, sys, tempfile
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H)
import nohome_group as N
L = 'listed: unbooked, unreached'
A = ['00000001\ts\t' + L, '00000001\tt\tSTOP unbooked and reached', '00000002\ts\t' + L, '00000002\tt\tSTOP unbooked and reached',
     '00000002\tu\tbooked addr EQ (00000009, reached)', '00000003\tu\tbooked addr EQ (00000009, reached)', '00000003\tv\t' + L]
B = N.group(A)
assert B[0] == '00000001,00000002\ts\t' + L                                  # one copy, two rows
assert [l for l in B if 'STOP' in l] == [A[1], A[3]]                         # a STOP line stays one per row
assert [l for l in B if 'booked addr' in l] == [A[4], A[5]]                  # so does a graded one
assert B[-1] == A[6] and len(B) == 6                                         # a copy of one row stays as it was
assert sorted(N.ungroup(B)) == sorted(A) and N.group([]) == []
with tempfile.TemporaryDirectory() as d:
    p = os.path.join(d, 'f'); open(p, 'w').write('\n'.join(A) + '\n')
    r = subprocess.run([sys.executable, os.path.join(H, 'nohome_group.py'), p], capture_output=True, text=True)
    assert r.returncode == 0 and open(p).read().splitlines() == B, r.stderr
    q = '00000001,00000002\ts\t' + L; open(p, 'w').write(q + '\n')           # a first field that holds a comma already: refused, file untouched
    r = subprocess.run([sys.executable, os.path.join(H, 'nohome_group.py'), p], capture_output=True, text=True)
    assert r.returncode != 0 and open(p).read() == q + '\n'
print('nohome_group: all pass')
