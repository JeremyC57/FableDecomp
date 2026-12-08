#!/bin/bash
# scan1.sh <src.cpp> <tag> <sym1> [sym2...]: compile a landed source (base flags + its // Flags line), print symeq hash per symbol, delete the obj
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
src=$1; tag=$2; shift 2
fl=$(grep -m1 '^// Flags:' $src | sed 's#^// Flags:##; s#(none)##')
out=$A/x/scan/$tag; mkdir -p $out
[ -n "$NOGATE" ] && o="" || o=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $src 2>&1 | grep 'error' | grep -v 'fable_string.h:495:150' | grep -v 'error generated')
if [ -n "$o" ]; then echo -e "$tag\tCLANGFAIL\t$(echo "$o"|head -1|cut -c1-120)"; rm -rf $out; exit 0; fi
cp $src $out/row.cpp
cd $W && FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS timeout 200 python3 - "$out" $fl >/dev/null 2>&1 <<'PY'
import sys
sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
out=Path(sys.argv[1]); e=V.env()
V.cl(["/nologo","/c"]+V.BASE_FLAGS+sys.argv[2:]+V.ROW_DEFINES+[f"/Fo{out/'row.obj'}",str(out/'row.cpp')],e)
PY
if [ ! -s $out/row.obj ]; then echo -e "$tag\tNOOBJ"; rm -rf $out; exit 0; fi
r="$tag\tOK"
for s in "$@"; do h=$(python3 $S/w23/tools/symeq.py "$s" $out/row.obj | awk '{print $1":"$2}'); r="$r\t$h"; done
echo -e "$r"; rm -rf $out
