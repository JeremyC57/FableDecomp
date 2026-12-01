#!/usr/bin/env bash
# job_pr4.sh: new-side-only probe of the PR rows that 0x0088ED20's VC7.1 hang (cl TIMEOUT x4) cut off in batch PR. Serial.
set -u
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; W=$S/w22/wfn2/P4; L=$W/work/job_pr4.log
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused" >> $L; exit 3; }
SIDES=n bash $W/tools/runpair_sides.sh PR4 >> $L 2>&1
PT= bash $W/tools/probe569.sh 9db0ov 008a9db0 $W/drafts/008a9db0_ov.cpp $W/ov/gossip1 >> $L 2>&1
echo JOB_PR4_DONE >> $L
