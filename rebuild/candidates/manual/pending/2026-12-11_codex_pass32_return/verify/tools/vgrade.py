# vgrade.py <payload> <oracle> : verify_and_land (recheck mode, 180 s step limit) with the flag / pragma sweep disabled: a row grades on its own // Flags: only.
import sys, os, subprocess
sys.path.insert(0, os.environ['FABLE_REPO'] + "/tools/decomp_pipeline")
import verify_and_land as V
def run_tool(exe, args, e, _t=180):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=_t)
    except subprocess.TimeoutExpired:
        print(f"  TIMEOUT {exe}", flush=True); return subprocess.CompletedProcess(cmd, 124, "", "timeout")
V.run_tool = run_tool
V.EXTRA_FLAGSETS = [[]]
_p = V.parity_of
def parity_no_sweep(src, *a, **k):
    if src.startswith('#pragma optimize('): return ("NO_SWEEP", None, None)
    return _p(src, *a, **k)
V.parity_of = parity_no_sweep
sys.argv = ["verify_and_land.py", sys.argv[1], sys.argv[2], "--recheck-landed"]
V.main()
