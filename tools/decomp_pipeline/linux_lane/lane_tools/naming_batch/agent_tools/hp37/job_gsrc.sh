#!/usr/bin/env bash
# job_gsrc.sh <tag> <addr> <src> <leaf> [overlay]: witness501 grade_src of <src>'s <leaf> against retail <addr> (timeout 900); the overlay
# (FABLE_HDR_OVERLAY) only when given (new side).
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; W=$S/w22/agentHP37; export RV_A=$W/rv W501_OWNER=HP31 W501_COMPILE_ONLY=1; unset FABLE_HDR_OVERLAY
[ -n "$5" ] && export FABLE_HDR_OVERLAY=$5
timeout 900 python3 -I -B $W/tools/witness501s.py grade_src $1 $2 $3 "$4" > $W/work/gsrc_$1_$2.out 2>&1
echo "DONE rc=$?" >> $W/work/gsrc_$1_$2.out
