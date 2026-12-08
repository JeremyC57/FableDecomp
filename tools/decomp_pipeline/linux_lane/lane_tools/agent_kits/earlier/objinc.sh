#!/bin/bash
# objinc.sh <overlay dir|none> <outdir> <src>...: compile each source (base flags + its // Flags line, ROW_DEFINES) with the given header overlay;
# writes <outdir>/<basename>.dis (objdump -dr, addresses kept) and .nm. Waits on LANDING_IN_PROGRESS.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
W=$S/w23/wt_DEF32; ov=$1; out=$2; shift 2; mkdir -p $out
for src in "$@"; do while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  b=$(basename $src .cpp); fl=$(grep -m1 '^// Flags:' $src | sed 's#^// Flags:##; s#(none)##; s#none##')
  cp $src $out/$b.cpp
  ( cd $W && FABLE_ROOT=$W FABLE_HDR_OVERLAY=$ov timeout 200 python3 - "$out/$b" $fl >/dev/null 2>&1 <<'PY'
import sys
sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
o=sys.argv[1]; e=V.env()
V.cl(["/nologo","/c"]+V.BASE_FLAGS+sys.argv[2:]+V.ROW_DEFINES+[f"/Fo{o}.obj",o+".cpp"],e)
PY
  )
  if [ -s $out/$b.obj ]; then objdump -dr --no-show-raw-insn $out/$b.obj | tail -n +3 > $out/$b.dis; nm $out/$b.obj > $out/$b.nm; objdump -s $out/$b.obj | grep -v "file format" | grep -v "^Contents of section .debug" > $out/$b.raw; rm $out/$b.obj; else echo NOOBJ > $out/$b.dis; fi
done; echo OBJINC_DONE
