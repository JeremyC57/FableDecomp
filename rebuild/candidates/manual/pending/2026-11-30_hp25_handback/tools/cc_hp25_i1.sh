#!/usr/bin/env bash
# cc_hp25_i1.sh (HP25): item 1 deciding objects: HEAD (root_head) v new (root_new1) 0x00443D70 / 0x00444EB0. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/NPlayerGuiCDrawQuestInfo_CDrawQuestInfo_00443d70.cpp $O/head_00443d70.obj > $O/head_00443d70.log 2>&1
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/CLandscapeBackgroundPatch_vectordeletingdestructor_00444eb0.cpp $O/head_00444eb0.obj > $O/head_00444eb0.log 2>&1
for a in 00443d70 00444eb0; do
  FABLE_ROOT=$A/work/root_new1 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
echo JOBDONE > $A/work/cc_i1.done
