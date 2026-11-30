#!/usr/bin/env bash
# cc_hp23_i1.sh (HP23): item 1 deciding objects HEAD (root_head, landed source) v new (root_new, rows/i1) for 0x008E5F00 / 0x008E5FB0. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/8e/CTCPhysicsStandard_PerformForceUpdates_008e5f00.cpp $O/head_008e5f00.obj > $O/head_008e5f00.log 2>&1
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/8e/CThing_AddToRenderList_008e5fb0.cpp $O/head_008e5fb0.obj > $O/head_008e5fb0.log 2>&1
for a in 008e5f00 008e5fb0; do
  FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
echo JOBDONE > $A/work/cc_i1.done
