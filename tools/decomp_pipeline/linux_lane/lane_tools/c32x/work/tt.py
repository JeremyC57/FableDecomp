#!/usr/bin/env python3
"""tt.py <addr> <row.obj> <test.cpp> <workdir> [pass pattern]: compile the test (/Od), link it with the row object (the
FABLE_TEST_LINK_SUBJECT route), run it under Wine and print PASS / FAIL / TCC_FAIL / LINK_FAIL plus its stdout, through
verify_and_land.behaviour_of (the grader's own test step). Default pattern: `<addr>_TEST PASS`. Run under the lane env
(source $C/env.sh; c32_lane)."""
import sys, os, subprocess
from pathlib import Path
W = os.environ["FABLE_ROOT"]; sys.path.insert(0, f"{W}/tools/decomp_pipeline")
import verify_and_land as V
a, obj, test, work = sys.argv[1].lower(), Path(sys.argv[2]).resolve(), Path(sys.argv[3]), Path(sys.argv[4]).resolve()
patt = sys.argv[5] if len(sys.argv) > 5 else f"{a}_TEST PASS"
work.mkdir(parents=True, exist_ok=True)
res = V.behaviour_of(test.read_text(encoding="utf-8"), a, patt, work, V.env(), obj)
exe = work / f"{a}.exe"
if exe.exists():
    r = subprocess.run(([V.WINE] if V.WINE else []) + [str(exe)], capture_output=True, text=True, errors="replace", env=V.env(), timeout=600)
    print((r.stdout or "")[-4000:])
print(res)
