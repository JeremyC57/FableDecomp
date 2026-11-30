#!/usr/bin/env bash
# cc_hp24_i1c.sh (HP24): item 1 experiment: the Melee scratch 0x0043B570 without FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF (root_gate1).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1
FABLE_ROOT=$A/work/root_gate1 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/0043b570_melee_nocr.cpp $O/scr_0043b570_melee_nocr.obj > $O/scr_0043b570_melee_nocr.log 2>&1
echo JOBDONE > $A/work/cc_i1c.done
