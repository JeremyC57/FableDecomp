#!/usr/bin/env bash
# job_base.sh: base tracker dry run (HEAD tree) -> work/trk/base1. Sequential; no compile beside it.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530
bash $A/hptools/job_trk.sh base1 -
echo JOBDONE > $A/work/base1.done
