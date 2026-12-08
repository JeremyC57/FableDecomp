"""jcmp.py <retail.dis> <ours.dis> : compare jump/call-local targets by instruction index (pads stripped; a target on a pad maps to
   the next real instruction). Complements dcmp.py / fg.py, which normalise jump targets away."""
import sys, re
def load(p):
    L = [l.rstrip("\n") for l in open(p) if l.strip()]
    pad = lambda l: bool(re.search(r'  (lea (e..), \[\2\]|lea esp, \[esp\]|mov edi, edi|nop)\s*$', l))
    idx = {}; real = []; pending = []
    for l in L:
        a = int(l.split()[0], 16)
        if pad(l): pending.append(a); continue
        for p_ in pending: idx[p_] = len(real)
        pending = []; idx[a] = len(real); real.append(l)
    return real, idx
A, ia = load(sys.argv[1]); B, ib = load(sys.argv[2])
print("instructions", len(A), len(B)); bad = 0; n = 0
for k, (x, y) in enumerate(zip(A, B)):
    mx = re.search(r'  (j\w+) 0x([0-9a-f]+)$', x); my = re.search(r'  (j\w+) 0x([0-9a-f]+)$', y)
    if bool(mx) != bool(my): bad += 1; print("shape", x, "|", y); continue
    if not mx: continue
    n += 1
    tx = ia.get(int(mx.group(2), 16)); ty = ib.get(int(my.group(2), 16))
    if mx.group(1) != my.group(1) or tx != ty: bad += 1; print("target", k, x[:60], "->", tx, "|", y[:60], "->", ty)
print("jumps compared", n, "differing", bad)
