#!/usr/bin/env bash
# job_cen.sh: HEAD compiles of the W4 targets' self rows and the co-binders (definer link sets, census objects). Serial.
set -u
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; W=$S/w22/wfn2/P4; L=$W/work/job_cen.log
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused" >> $L; exit 3; }
bash $W/tools/census569.sh t1 006af630 0063a300 007f1ac0 008ae160 008ae5e0 008ae810 008aea40 004c7990 00662b10 006a15a0 008eff40 008f0450 008f0570 >> $L 2>&1
echo JOB_CEN_DONE >> $L
