#!/bin/bash
# census8a98.sh: def7/def8 run 1 census: compile every landed source naming a 0x013B8A98 / 0x013B8AAC spelling (base flags + // Flags line,
# no overlay), print the global symbols matching the campaign tokens that the object references (U) or defines (D)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32
PAT='GPreviousSelected|g_frontEndNodeList|g_ListRegistry|g_ComponentList|g_ActiveListHead|g_BoastList|g_QuickAccessList|g_PendingList|MenuStack_013b8a98|g_pActiveScrollingViewport|PViewportListeningToMouse'
one(){ src=$1; tag=$(basename $src .cpp | grep -oE '[0-9a-f]{8}$')
  while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  fl=$(grep -m1 '^// Flags:' $src | sed 's#^// Flags:##; s#(none)##')
  out=$A/x/c8/$tag; mkdir -p $out; cp $src $out/row.cpp
  ( cd $W && FABLE_ROOT=$W timeout 200 python3 - "$out" $fl >/dev/null 2>&1 <<'PY'
import sys
sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
from pathlib import Path
out=Path(sys.argv[1]); e=V.env()
V.cl(["/nologo","/c"]+V.BASE_FLAGS+sys.argv[2:]+V.ROW_DEFINES+[f"/Fo{out/'row.obj'}",str(out/'row.cpp')],e)
PY
  )
  if [ ! -s $out/row.obj ]; then echo -e "$tag\tNOOBJ\t$(basename $src)"; rm -rf $out; return; fi
  s=$(nm $out/row.obj 2>/dev/null | grep -E "$PAT" | awk '{print $(NF-1)":"$NF}' | sort -u | tr '\n' ' ')
  echo -e "$tag\tOK\t${s:-(none)}\t$(basename $src)"; rm -rf $out; }
export -f one; export S A W PAT
cat $A/census_files2.txt | sed "s#^\./#$W/rebuild/src/compiled/#" | xargs -P 2 -I{} bash -c 'one {}' > $A/x/census8a98_2.tsv 2>&1
echo CENSUS_DONE
