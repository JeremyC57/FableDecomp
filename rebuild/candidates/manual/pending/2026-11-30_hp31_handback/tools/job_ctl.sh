#!/usr/bin/env bash
# job_ctl.sh <tag> <list>: HP26 item 1, compile-only witness of the rows in <list> on HEAD (no overlay): pre, then one per row (timeout 900).
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; W=$S/w22/agentHP31; export RV_A=$W/rv W501_OWNER=HP31 W501_COMPILE_ONLY=1; unset FABLE_HDR_OVERLAY
T=$W/tools/witness501.py; O=$W/work/$1
python3 -I -B $T pre $1 $2 > $O.pre.out 2>&1
for a in $(cat $2); do timeout 900 python3 -I -B $T one $1 $a >> $O.one.out 2>&1; echo "one $a rc=$?" >> $O.one.out; done
echo DONE > $O.done
