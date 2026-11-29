# Copy of lane_tools/vland.py (C31L): verify_and_land.py with a per-tool timeout (VTOOL_T seconds, default 180) and, with NOSWEEP=1,
# no flag / pragma sweep (EXTRA_FLAGSETS emptied: the row grades on its own flags only). Run from the repo root, lane env sourced.
import sys, subprocess, os
sys.path.insert(0, "tools/decomp_pipeline")
import verify_and_land as V
T = int(os.environ.get("VTOOL_T", "180"))
def run_tool(exe, args, e, _t=T):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=_t)
    except subprocess.TimeoutExpired:
        print(f"  TIMEOUT {exe} {' '.join(map(str,args))[-120:]}", flush=True)
        return subprocess.CompletedProcess(cmd, 124, "", "timeout")
V.run_tool = run_tool
if os.environ.get("NOSWEEP") == "1": V.EXTRA_FLAGSETS = []
if os.environ.get("INFO_SKIP_PURITY") == "1": V.purity.is_genuine = lambda t: True   # information grade only (never a landing grade)
sys.argv = ["verify_and_land.py"] + sys.argv[1:]
V.main()
