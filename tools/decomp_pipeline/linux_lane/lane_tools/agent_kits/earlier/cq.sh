#!/bin/bash
# cq.sh <src.cpp> <outdir> [extra flags]: quick VC7.1 compile (base flags), cl output streamed to outdir/cl.txt, timeout CLT (default 90s)
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50
src=$(realpath $1); out=$(realpath -m $2); shift 2
o=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w $(echo ${HOV:-$A/HEADERS} | tr ":" "\n" | sed "s/^/-I /") -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $src 2>&1 | grep error | grep -v "^1 error generated\|errors generated\|fable_string.h:49[57]")
[ -n "$o" ] && { echo "CLANG FAIL"; echo "$o" | head -5; exit 1; }
mkdir -p $out; cp $src $out/row.cpp; rm -f $out/row.obj
cd $W && FABLE_ROOT=${ROOT:-$W} FABLE_HDR_OVERLAY=${HOV:-$A/HEADERS} python3 - "$out" "$@" <<'PY'
import sys,os,subprocess
sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
out=Path(sys.argv[1]); e=V.env()
args=["/nologo","/c"]+V.BASE_FLAGS+sys.argv[2:]+V.ROW_DEFINES+[f"/Fo{out/'row.obj'}",str(out/'row.cpp')]
cmd=([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args)
f=open(out/'cl.txt','w')
p=subprocess.Popen(cmd,stdout=f,stderr=subprocess.STDOUT,env=e)
try: p.wait(timeout=int(os.environ.get("CLT","90")))
except subprocess.TimeoutExpired:
    p.kill(); p.wait(); print("CL TIMEOUT pid",p.pid)
PY
grep -i "error\|warning C4" $out/cl.txt | head -5
[ -f $out/row.obj ] && objdump -dr --no-show-raw-insn $out/row.obj > $out/row.dis 2>/dev/null && echo "obj ok"
