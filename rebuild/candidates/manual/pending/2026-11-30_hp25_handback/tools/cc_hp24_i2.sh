#!/usr/bin/env bash
# cc_hp24_i2.sh (HP24): item 2 deciding objects: HEAD (root_head) v new (root_new2 = HEAD + engine/NPlayerGui_CDrawMiniMap.h) 0x00443CF0 / 0x00444E90. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/CMiniMapDisplay_ClearPrimitiveHandles_00443cf0.cpp $O/head_00443cf0.obj > $O/head_00443cf0.log 2>&1
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/CLandscapeBackgroundPatch_vectordeletingdestructor_00444e90.cpp $O/head_00444e90.obj > $O/head_00444e90.log 2>&1
for a in 00443cf0 00444e90; do
  FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
echo JOBDONE > $A/work/cc_i2.done
