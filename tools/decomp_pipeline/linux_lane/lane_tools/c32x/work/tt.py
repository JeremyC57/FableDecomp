#!/usr/bin/env python3
"""tt.py <addr> <row.obj> <test.cpp> <workdir> [pass pattern]: compile the test (/Od), link it with the row object (the
FABLE_TEST_LINK_SUBJECT route), run it under Wine and print PASS / FAIL / TCC_FAIL / LINK_FAIL plus its stdout, through
verify_and_land.behaviour_of (the grader's own test step). Default pattern: `<addr>_TEST PASS`. Run under the lane env
(source $C/env.sh; c32_lane)."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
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
if res in ("TCC_FAIL", "LINK_FAIL"):   # show the tool output the grader swallows
    tp, tobj = work / f"{a}.test.cpp", work / f"{a}.t.obj"
    if res == "TCC_FAIL":
        r = V.cl(["/nologo", "/c", "/Od", "/W3", f"/Fo{tobj}", str(tp)], V.env())
    else:
        r = V.run_tool(V.VC / "bin" / "link.exe", ["/nologo", f"/out:{exe}", str(obj), str(tobj)], V.toolset_env(V.env()))
    print(((r.stdout or "") + (r.stderr or ""))[-6000:])
