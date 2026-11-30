#!/usr/bin/env bash
# census_dr.sh <outdir> <addrs.txt>: HEAD compile-only census (root_head, catalog flags) of the listed rows. Sequential, one job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=${ROOTDIR:-$A/work/root_head} python3 -I -B $A/tools/census_cc.py $1 $2 > $1.out 2>&1
echo JOBDONE >> $1.out
