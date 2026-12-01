#!/usr/bin/env bash
# job_pr.sh: probe pass over every drafted pool row (batch PR): runpair481 (vland --recheck-landed HEAD v new, one compile at a time),
# then llvm-nm defined / undefined of each HEAD and new object into work/pr_nm/. Serial.
set -u
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; W=$S/w22/wfn2/P4; L=$W/work/job_pr.log
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused" >> $L; exit 3; }
bash $W/tools/runpair481.sh PR >> $L 2>&1
mkdir -p $W/work/pr_nm
for k in h n; do for o in $(find $W/work/wd_PR$k -name '*.obj'); do a=$(basename $o .obj); llvm-nm $o > $W/work/pr_nm/${a}_$k.nm 2>&1; done; done
echo JOB_PR_DONE >> $L
