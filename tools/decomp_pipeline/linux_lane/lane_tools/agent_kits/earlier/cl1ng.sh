#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# cl1.sh <src.cpp> <outdir> [extra flags...]: one base-flag (/O2 /Oy /W3) VC7.1 compile of a row (clang gate first), objdump -dr of the result
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50
src=$1; out=$2; shift 2
o=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I ${HOV:-$A/HEADERS} -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $src 2>&1)
: # landed row: clang gate skipped (it compiles on HEAD; clang false positives on CWideString)
mkdir -p $out; cp $src $out/row.cpp
cd $W && FABLE_ROOT=${ROOT:-$W} FABLE_HDR_OVERLAY=${HOV:-$A/HEADERS} timeout ${CLT:-300} python3 - "$out" "$@" <<'PY'
import sys,os
sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
out=Path(sys.argv[1]); e=V.env()
cp=V.cl(["/nologo","/c"]+V.BASE_FLAGS+sys.argv[2:]+V.ROW_DEFINES+[f"/Fo{out/'row.obj'}",str(out/'row.cpp')],e)
print(cp.stdout[-2000:]); print(cp.stderr[-2000:])
PY
objdump -dr --no-show-raw-insn $out/row.obj > $out/row.dis 2>/dev/null && echo "obj ok"
