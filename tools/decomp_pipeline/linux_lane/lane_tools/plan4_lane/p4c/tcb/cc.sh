#!/bin/bash
# cc.sh ADDR OUTOBJ : compile the worktree row for ADDR with its catalog flags
S=/tmp/claude-0/s/998039617953/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c10; cd $FABLE_ROOT
a=$1; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp)
fl=$(python3 - "$a" <<'PY'
import sys; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
kv=CP.catalog('.').get(sys.argv[1].lower()) or CP.catalog('.').get(sys.argv[1].upper()) or {}
print(' '.join(f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3','none')))
PY
)
C32X_CC_TIMEOUT=400 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $2 $fl > $2.log 2>&1; echo "cc $a rc=$? flags=[$fl]"
