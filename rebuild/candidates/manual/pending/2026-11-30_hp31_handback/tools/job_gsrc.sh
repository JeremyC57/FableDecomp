#!/usr/bin/env bash
# job_gsrc.sh <tag> <addr> <src> <leaf> [overlay]: witness501 grade_src of <src>'s <leaf> against retail <addr> (timeout 900); the overlay
# (FABLE_HDR_OVERLAY) only when given (new side).
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; W=$S/w22/agentHP31; export RV_A=$W/rv W501_OWNER=HP31 W501_COMPILE_ONLY=1; unset FABLE_HDR_OVERLAY
[ -n "$5" ] && export FABLE_HDR_OVERLAY=$5
timeout 900 python3 -I -B $W/tools/witness501s.py grade_src $1 $2 $3 "$4" > $W/work/gsrc_$1_$2.out 2>&1
echo "DONE rc=$?" >> $W/work/gsrc_$1_$2.out
