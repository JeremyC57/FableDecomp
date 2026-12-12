#!/usr/bin/env python3
"""vgrade.py <payload.json> <oracle.tsv> [verify_and_land options, e.g. --recheck-landed]: verify_and_land.py (never --land) with a
hard timeout on every compile / link / test (C32X_STEP_TIMEOUT, default 180 s; a hung Wine cl.exe becomes a failed step). Run from
the repo (or shadow) root with the lane env: the root is FABLE_ROOT. Objects land under LANDVERIFY_WORK (<aa>/<bb>/<addr>/).
Strict grading: LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 in the environment."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys, os, subprocess
R = os.environ.get("FABLE_ROOT") or os.getcwd(); sys.path.insert(0, f"{R}/tools/decomp_pipeline")
import verify_and_land as V
T = int(os.environ.get("C32X_STEP_TIMEOUT", "180"))
def run_tool(exe, args, e, _t=T):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=_t)
    except subprocess.TimeoutExpired:
        print(f"  TIMEOUT {exe} {' '.join(map(str, args))[-120:]}", flush=True)
        return subprocess.CompletedProcess(cmd, 124, "", "timeout")
V.run_tool = run_tool
if "--land" in sys.argv: sys.exit("vgrade.py never lands: the coordinator lands")
sys.argv = ["verify_and_land.py"] + sys.argv[1:]
V.main()
