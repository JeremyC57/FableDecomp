#!/usr/bin/env python3
"""cc.py <src.cpp> <out.obj> [extra cl flags...]: compile one TU exactly as verify_and_land grades it (base /O2 /Oy /W3, the row
defines verify_and_land adds for those flags, its include path and toolset), with a hard timeout (C32X_CC_TIMEOUT, default 150 s).
Prints `rc=<n>` and cl's diagnostics; exit status = cl's (124 on timeout). Run under the lane env (fx/cc.sh does that)."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys, os, subprocess
from pathlib import Path
W = os.environ["FABLE_ROOT"]; sys.path.insert(0, f"{W}/tools/decomp_pipeline")
import verify_and_land as V
T = int(os.environ.get("C32X_CC_TIMEOUT", "150"))
def run_tool(exe, args, e, _t=T):
    cmd = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
    try: return subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd, 124, "", f"TIMEOUT after {_t} s")
V.run_tool = run_tool
src, obj = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(); extra = sys.argv[3:]
obj.parent.mkdir(parents=True, exist_ok=True); obj.unlink(missing_ok=True)
flags = V.BASE_FLAGS + extra
r = V.cl(["/nologo", "/c"] + flags + V.row_defines(flags) + [f"/Fo{obj}", str(src)], V.env())
print(f"rc={r.returncode}"); out = (r.stdout or "") + (r.stderr or "")
for l in out.splitlines():
    if l.strip() and not l.strip().endswith(".cpp"): print(l)
sys.exit(r.returncode if r.returncode else (0 if obj.exists() else 1))
