#!/usr/bin/env bash
# job_w4.sh: W4 full per-row gate chain, serial (one heavy compile at a time): runpair (vland HEAD v new), strict r449d, g569
# (objcmp / .drectve / defined-symbol sets / callee pairs / pk_all --leaf HEAD + new), name_gate HEAD v new.
set -u
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; W=$S/w22/wfn2/P4; L=$W/work/job_w4.log
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused" >> $L; exit 3; }
bash $W/tools/runpair481.sh W4 >> $L 2>&1; echo RUNPAIR_OK >> $L
bash $W/tools/strictpair485.sh W4 >> $L 2>&1; echo STRICT_OK >> $L
bash $W/tools/g569.sh W4 >> $L 2>&1; echo G569_OK >> $L
bash $W/tools/ng569.sh W4 >> $L 2>&1
echo JOB_W4_DONE >> $L
