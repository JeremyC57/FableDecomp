#!/usr/bin/env bash
# cc_hp22_i2b.sh (HP22): item 2 new objects again after the handle-dtor opt-ins (root_new). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2
for a in 00441cb0 00442da0; do FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1; done
echo JOBDONE > $A/work/cc_i2b.done
