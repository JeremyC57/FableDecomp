#!/usr/bin/env python3
"""landfit.py: landing minutes against owner rows for today's advisor-work kits (t04..n09): floor and per-row slope (least squares)."""
import os, re, subprocess, sys
import nwlib
A = os.path.join(nwlib.ROOT, "rebuild/candidates/manual/pending/2026-12-15_advisor_work")
def sec(t): h, m, s = map(int, t.split(":")); return h * 3600 + m * 60 + s
st = {}; dur = {}
for l in open(sys.argv[1] if len(sys.argv) > 1 else "../landq.log", errors="replace"):
    m = re.match(r"^(\d\d:\d\d:\d\d) (\S+) (start|landed)", l)
    if not m: continue
    if m.group(3) == "start": st[m.group(2)] = sec(m.group(1))
    elif m.group(2) in st: dur[m.group(2)] = (sec(m.group(1)) - st.pop(m.group(2))) / 60.0
pts = []
for k, d in sorted(dur.items()):
    p = os.path.join(A, k)
    if not os.path.isdir(p) or d <= 0: continue
    n = 0
    for f in ("OWNERS.tsv", "ROWS.txt", "NEW_ROWS.tsv"):
        q = os.path.join(p, f)
        if os.path.exists(q): n += sum(1 for l in open(q) if re.match(r"^(0x)?[0-9a-fA-F]{8}\b", l))
    pts.append((k, n, d))
for k, n, d in pts: print("%s\trows=%d\t%.1f min" % (k, n, d))
x = [p[1] for p in pts if p[1] > 0]; y = [p[2] for p in pts if p[1] > 0]
n = len(x); mx = sum(x) / n; my = sum(y) / n
b = sum((a - mx) * (c - my) for a, c in zip(x, y)) / sum((a - mx) ** 2 for a in x); a0 = my - b * mx
print("fit over %d kits with at least one row (t01 and t02, table batches with 0 rows, left out): minutes = %.2f + %.3f * rows  (%.1f s per row)" % (n, a0, b, b * 60))
