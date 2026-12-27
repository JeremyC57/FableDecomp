#!/usr/bin/env python3
"""lnk.py <out_dir> <obj>...: a real VC7.1 link of the objects (link.exe /DLL /NOENTRY /FORCE:UNRESOLVED, LINK= cleared), to see
LNK2005 / LNK1169 duplicate definitions that a selection read (tools/deflink.py) can only predict. Prints rc and the LNK2005 lines.
The arguments go to link.exe in a response file: a kit of about 340 objects passes the 32,767 characters of a Windows command line.
<out_dir>/link.log is written only when the link ran to an end (an image, or LNK1169 with its LNK2005 lines). Otherwise the output goes to
link_failed.txt and lnk.py exits 1, so a link that never ran is not read as one without duplicate definitions."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import os, re, subprocess
from pathlib import Path
W = os.environ["FABLE_ROOT"]; sys.path.insert(0, f"{W}/tools/decomp_pipeline")
import verify_and_land as V
out = Path(sys.argv[1]).resolve(); out.mkdir(parents=True, exist_ok=True); objs = [str(Path(o).resolve()) for o in sys.argv[2:]]
for f in ("link.log", "link_failed.txt", "lnk.dll"): (out / f).unlink(missing_ok=True)   # nothing of an earlier run is read
e = V.toolset_env(V.env()); e.pop("LINK", None)
rsp = out / "lnk.rsp"; rsp.write_text("".join(f'"{a}"\n' for a in V.tool_args(["/nologo", "/DLL", "/NOENTRY", "/FORCE:UNRESOLVED", f"/out:{out / 'lnk.dll'}"] + objs)))
cmd = ([V.WINE] if V.WINE else []) + [str(V.VC / "bin" / "link.exe")] + ["@" + a for a in V.tool_args([str(rsp)])]
r = subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=e, timeout=300)
txt = (r.stdout or "") + (r.stderr or ""); fatal = set(re.findall(r"fatal error (LNK\d+)", txt))
ran = fatal == {"LNK1169"} and "LNK2005" in txt or not fatal and r.returncode == 0 and (out / "lnk.dll").exists()
open(out / ("link.log" if ran else "link_failed.txt"), "w").write(txt)
if not ran: print(f"rc={r.returncode} the link did not run to an end: {(txt.strip().splitlines() or ['no output'])[-1][:300]}"); sys.exit(1)
dup = [l for l in txt.splitlines() if "LNK2005" in l or "LNK1169" in l]
print(f"rc={r.returncode} LNK2005/LNK1169 lines={len(dup)}"); [print(l) for l in dup]   # every line: kits compare these lists, and a truncated list can hide a gained clash (r14, 2026-12-15)
