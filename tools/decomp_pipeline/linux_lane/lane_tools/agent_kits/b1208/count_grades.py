#!/usr/bin/env python3
"""count_grades.py <W> [<W> ...]: the 50-grade escalation counter for the 2026-12-08 B authoring run.
A grade = one variant fg.py compiled and compared (an ATTEMPTS.log line whose result is MATCH, RELOCATION_MATCH or DIFFER...).
SRC_FAIL / TIMEOUT / tool errors are not grades. A three-variant fg.py call is three grades. Prints: <addr> <grades> <best line>."""
import os, re, sys
for W in sys.argv[1:]:
    n = 0; best = None; bd = None
    p = os.path.join(W, "ATTEMPTS.log")
    for l in (open(p, errors="replace") if os.path.exists(p) else []):
        m = re.search(r" grade \S+ (RELOCATION_MATCH|MATCH|DIFFER\((\d+)v(\d+)\)\S*)", l)
        if not m: continue
        n += 1
        d = 0 if not m.group(2) else abs(int(m.group(2)) - int(m.group(3))) + 1
        if bd is None or d < bd: bd, best = d, l.strip()[:160]
    print(os.path.basename(os.path.normpath(W)), n, best or "-")
