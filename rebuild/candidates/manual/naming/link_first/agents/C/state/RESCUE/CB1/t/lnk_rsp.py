#!/usr/bin/env python3
"""lnk.py <out_dir> <obj>...: a real VC7.1 link of the objects (link.exe /DLL /NOENTRY /FORCE:UNRESOLVED, LINK= cleared), to see
LNK2005 / LNK1169 duplicate definitions that a selection read (tools/deflink.py) can only predict. Prints rc and the LNK2005 lines."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import os, subprocess
from pathlib import Path
W = os.environ["FABLE_ROOT"]; sys.path.insert(0, f"{W}/tools/decomp_pipeline")
import verify_and_land as V
out = Path(sys.argv[1]).resolve(); out.mkdir(parents=True, exist_ok=True); objs = [str(Path(o).resolve()) for o in sys.argv[2:]]
e = V.toolset_env(V.env()); e.pop("LINK", None)
cmd = ([V.WINE] if V.WINE else []) + [str(V.VC / "bin" / "link.exe")] + V.tool_args(["/nologo", "/DLL", "/NOENTRY", "/FORCE:UNRESOLVED", f"/out:{out / 'lnk.dll'}"] + objs)
rsp = out / "lnk.rsp"; n = cmd.index("/nologo"); rsp.write_text("\n".join('"%s"' % x for x in cmd[n:]) + "\n"); cmd = cmd[:n] + V.tool_args(["@" + str(rsp)])   # trial copy: arguments through a response file
r = subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=300)
txt = (r.stdout or "") + (r.stderr or ""); open(out / "link.log", "w").write(txt)
dup = [l for l in txt.splitlines() if "LNK2005" in l or "LNK1169" in l]
print(f"rc={r.returncode} LNK2005/LNK1169 lines={len(dup)}"); [print(l) for l in dup]   # every line: kits compare these lists, and a truncated list can hide a gained clash (r14, 2026-12-15)
