#!/usr/bin/env bash
# cc_hp24_i2e.sh (HP24): item 2 final check: new 0x00443CF0 / 0x00444E90 recompiled (new3_*) on root_new2 with the final header text (the slot comment edit)
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2
for a in 00443cf0 00444e90; do FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/$a.cpp $O/new3_$a.obj > $O/new3_$a.log 2>&1; done
echo JOBDONE > $A/work/cc_i2e.done
