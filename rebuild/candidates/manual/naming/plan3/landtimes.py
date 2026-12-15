#!/usr/bin/env python3
"""landtimes.py [landq.log]: landing duration per kit (start -> landed), successes only; failures / restarts listed apart."""
import re, sys, statistics as st
p = sys.argv[1] if len(sys.argv) > 1 else "../landq.log"
start = {}; ok = []; bad = []
def sec(t): h, m, s = map(int, t.split(":")); return h * 3600 + m * 60 + s
for l in open(p, errors="replace"):
    m = re.match(r"^(\d\d:\d\d:\d\d) (\S+) start", l)
    if m: start[m.group(2)] = sec(m.group(1)); continue
    m = re.match(r"^(\d\d:\d\d:\d\d) (\S+) landed", l)
    if m and m.group(2) in start: ok.append((m.group(2), sec(m.group(1)) - start.pop(m.group(2)))); continue
    m = re.match(r"^(\d\d:\d\d:\d\d) (\S+?):? (FAILED|.*dirty)", l)
    if m: bad.append(l.strip()[:110])
for k, d in ok: print("%s\t%d s\t%.1f min" % (k, d, d / 60))
ds = [d for _, d in ok]
print("n=%d min=%.1f median=%.1f mean=%.1f max=%.1f (minutes)" % (len(ds), min(ds)/60, st.median(ds)/60, st.mean(ds)/60, max(ds)/60))
for fam in ("t0", "t1", "n", "r"):
    x = [d for k, d in ok if k.startswith(fam)]
    if x: print(" %s* n=%d median=%.1f" % (fam, len(x), st.median(x) / 60))
print("failures / stops:"); [print("  ", b) for b in bad]
