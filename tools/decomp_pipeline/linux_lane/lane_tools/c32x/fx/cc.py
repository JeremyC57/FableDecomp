#!/usr/bin/env python3
"""cc.py <src.cpp> <out.obj> [extra cl flags...]: compile one TU exactly as verify_and_land grades it (base /O2 /Oy /W3, the row
defines verify_and_land adds for those flags, its include path and toolset: the row's catalog `Compiler`, see catalog_toolset), with a hard timeout (C32X_CC_TIMEOUT, default 150 s).
Prints `rc=<n>` and cl's diagnostics; exit status = cl's (124 on timeout). Run under the lane env (fx/cc.sh does that)."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys, os, re, subprocess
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
def catalog_toolset(src):
    """The row's catalog `Compiler` value ('qfe4035' / 'rtm-vs2003'; '' = the default FABLE_VC71), as verify_and_land selects it at
    landing: read from the build_candidates.ps1 of the tree the source sits in (rebuild/src/compiled/<Source>). C32X_TOOLSET overrides
    it ('' forces the default); a source outside rebuild/src/compiled compiles with the default. (2026-12-19: orphan_check's step 3d
    compiled the libpk Dinkumware rows 0x00C28DC0.. with the WinDDK <vector> and counted their COMPILE_FAIL as uncleared orphans.)"""
    if "C32X_TOOLSET" in os.environ: return os.environ["C32X_TOOLSET"]
    s = src.as_posix(); k = s.rfind("/rebuild/src/compiled/")
    if k < 0: return ""
    rel = s[k + len("/rebuild/src/compiled/"):]
    try: ps = open(s[:k] + "/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read()
    except OSError: return ""
    for m in re.finditer(r"\bCompiler *= *'([^']*)'", ps):
        b = ps.rfind("[pscustomobject]@{", 0, m.start()); e = ps.find("\n    }", m.start())
        if re.search(r"\bSource *= *'%s'" % re.escape(rel), ps[b:e if e > 0 else len(ps)]): return m.group(1)
    return ""
ts = catalog_toolset(src); V.use_toolset(ts)
obj.parent.mkdir(parents=True, exist_ok=True); obj.unlink(missing_ok=True)
flags = V.BASE_FLAGS + extra
r = V.cl(["/nologo", "/c"] + flags + V.row_defines(flags) + [f"/Fo{obj}", str(src)], V.env())
print(f"rc={r.returncode}" + (f" toolset={ts}" if ts else "")); out = (r.stdout or "") + (r.stderr or "")
for l in out.splitlines():
    if l.strip() and not l.strip().endswith(".cpp"): print(l)
sys.exit(r.returncode if r.returncode else (0 if obj.exists() else 1))
