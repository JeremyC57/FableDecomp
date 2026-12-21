#!/usr/bin/env python3
"""prune.py SRC ADDR OWNEROBJ SYMBOL : greedy one-line removal of #define/#include lines from SRC while the row grades
MATCH/RELOCATION_MATCH and its SYMBOL COMDAT stays comdat_cmp IDENTICAL to OWNEROBJ's. Writes SRC.min.cpp; prints the result."""
import sys, subprocess, os, re
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; D=S+'/p9_pb1'
CC=S+'/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
src, a, oobj, sym = sys.argv[1:5]
lines = open(src).read().splitlines()
base = os.path.splitext(os.path.basename(src))[0]
def ok(ls):
    t = D+'/probe/pr_%s.cpp' % a
    open(t, 'w').write('\n'.join(ls)+'\n')
    r = subprocess.run(['bash', D+'/tools/try.sh', t, a], capture_output=True, text=True).stdout
    if not re.search(r'grade (MATCH|RELOCATION_MATCH)', r): return False
    c = subprocess.run(['python3', CC, sym, D+'/try/pr_%s/%s.obj' % (a, a), oobj], capture_output=True, text=True).stdout
    return c.strip().endswith('IDENTICAL')
if not ok(lines): print('BASE_FAIL'); sys.exit(2)
cand = [i for i, l in enumerate(lines) if re.match(r'#(define FABLE_|include )', l)]
keep = set(range(len(lines)))
def build(drop): return [l for i, l in enumerate(lines) if i not in drop]
dropped = set()
# ddmin-style: try removing chunks, halving the chunk size each round
n = len(cand); size = max(1, n // 2)
while size >= 1:
    rem = [i for i in cand if i not in dropped]
    for k in range(0, len(rem), size):
        chunk = set(rem[k:k+size])
        if ok(build(dropped | chunk)): dropped |= chunk
    if size == 1: break
    size //= 2
removed = len(dropped); lines = build(dropped)
open(src.replace('.cpp', '.min.cpp'), 'w').write('\n'.join(lines)+'\n')
print('PRUNED', removed, 'of', len(cand), 'left', len(cand)-removed)
