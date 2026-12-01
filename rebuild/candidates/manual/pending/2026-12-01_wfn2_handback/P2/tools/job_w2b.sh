#!/usr/bin/env bash
# job_w2b.sh: W2 gate re-run on the final row text (after the 0x00815C40 GetCombatRadius const respell and the Pick-any comments):
# runpair / strict / g569 / name_gate, then the 0x00661F90 definer census (c3) for the planted link. Serial, one compile at a time.
set -u
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; W=$S/w22/wfn2/P2; L=$W/work/job_w2b.log
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused" >> $L; exit 3; }
bash $W/tools/runpair481.sh W2 >> $L 2>&1
bash $W/tools/strictpair485.sh W2 >> $L 2>&1
bash $W/tools/g569.sh W2 >> $L 2>&1
echo GATES_DONE >> $L
bash $W/tools/ng569.sh W2 >> $L 2>&1
bash $W/tools/census569.sh c3 00661f90 >> $L 2>&1
echo JOB_W2B_DONE >> $L
