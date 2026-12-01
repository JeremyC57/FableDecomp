"""cl1.py <src.cpp> <tag> [overlay]: compile one draft with the verifier's base flags into work/cl1_<tag> (my folder) and print the
compiler output; no parity, no repo write (FABLE_ROOT = work/rsroot)."""
import sys, os
sys.dont_write_bytecode = True
W = "/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfb1/P3"
if os.path.exists(os.environ["S"] + "/LANDING_IN_PROGRESS"): sys.exit("LANDING_IN_PROGRESS: refused")
if len(sys.argv) > 3: os.environ["FABLE_HDR_OVERLAY"] = sys.argv[3]
sys.path.insert(0, W + "/work/rsroot/tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
work = Path(W) / "work" / ("cl1_" + sys.argv[2]); work.mkdir(parents=True, exist_ok=True)
src = Path(sys.argv[1]).read_text(encoding="utf-8")
(work / "x.cpp").write_text(V.vc71(src), encoding="utf-8")
e = V.env()
cp = V.cl(["/nologo", "/c"] + V.BASE_FLAGS + [f"/Fo{work/'x.obj'}", str(work / "x.cpp")], e)
print(cp.stdout[-3000:], cp.stderr[-1500:])
