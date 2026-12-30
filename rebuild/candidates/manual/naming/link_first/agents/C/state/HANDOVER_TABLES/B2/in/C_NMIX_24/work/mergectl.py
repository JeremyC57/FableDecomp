"""mergectl.py: puts later runs of single rows (j/two.log j/d980.log j/e120.log j/ea50.log ..) in the place of the older lines of these rows in ctl.log"""
import re,sys
B='SCRATCH/lanes/CD2/x24/'
def rd(f):
    o={}
    for l in open(f):
        m=re.match(r'([0-9a-f]{8}) (NOT CAUGHT|\d+ of)',l)
        if m: o.setdefault(m[1],[]).append(l)
    return {r:v for r,v in o.items() if re.search(r'errors noticed',v[-1])}
A=rd(B+'ctl.log')
for f in sys.argv[1:]: A.update(rd(B+f))
a=b=0
for r,v in A.items(): m=re.search(r' (\d+) of (\d+) errors',v[-1]); a+=int(m[1]); b+=int(m[2])
open(B+'ctl.log','w').write(''.join(''.join(A[r]) for r in sorted(A))+f'{len(A)} rows, {a} of {b} errors noticed\nCTLDONE\n'); print(len(A),a,b)
