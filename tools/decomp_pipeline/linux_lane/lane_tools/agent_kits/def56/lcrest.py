#!/usr/bin/env python3
# lcrest.py <run> <work>: land_check pre's stages after the claim check, run through land_check's own functions (repo root, S set):
# the per-row holds (T3 line, live lock, open claim naming the row), results, stale (+ HEAD grade and pk_head for post). The claim check itself
# (a DEF8 claim line) is the coordinator's.
import sys,re,os
from pathlib import Path
sys.path.insert(0,"tools/decomp_pipeline/linux_lane/lane_tools/coordinator")
import land_check as L
run,work=sys.argv[1],sys.argv[2]
rep=L.Report(work,"pre_rest")
try:
    A=L.addrs(run); t3=L.t3_mentions(); claims=L.newest_claims(); out=[]
    for a in A:
        if a in t3:
            rel=set(x for x in os.environ.get("REL","").split(",") if x)
            if rel and all(any(x.startswith(t) for t in rel) for x in t3[a]): rep.note(f"{a} T3 {','.join(t3[a])} (released by this run: --release-t3)")
            else: out.append(f"{a} T3 {','.join(t3[a])}")
        o=Path(L.S)/"w22/nflocks"/a/"owner"
        if o.exists() and o.read_text().strip()!="released": out.append(f"{a} lock {o.read_text().strip()}")
        for f in claims:
            if f[4] not in ("done","released") and re.search(r"0x"+a,f[2],re.I): out.append(f"{a} open claim {f[2][:60]}")
    if out: rep.bad(f"holds(rows): {len(out)} row(s) would be held",out)
    rep.ok(f"holds(rows): no T3 line, live lock or open claim names any of the {len(A)} rows (claim-line check left to the coordinator)")
    L.stage_results(rep,run); L.stage_stale(rep,run,work)
    print("PASS (after the claim check)")
except L.Fail: print("STOPPED")
rep.write()
