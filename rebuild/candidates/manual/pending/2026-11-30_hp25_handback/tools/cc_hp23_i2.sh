#!/usr/bin/env bash
# cc_hp23_i2.sh (HP23): item 2 deciding objects: HEAD (root_head) v new (root_new2) 0x00441EE0 / 0x00442F00, and the RHP20-1 scratch 0x0043B570
# with AbilityButtons on its header (rows/i2/0043b570_ab.cpp) v its control (HP22's rows/i2/0043b570_qai.cpp copied as 0043b570_ctl.cpp),
# both on root_gate2 (inc_new2 + HP21's waiting NPlayerGui_CDrawHealth.h). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/CPrimitiveHandleSet00441ee0_CPrimitiveHandleSet00441ee0_00441ee0.cpp $O/head_00441ee0.obj > $O/head_00441ee0.log 2>&1
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/CLandscapeBackgroundPatch_vectordeletingdestructor_00442f00.cpp $O/head_00442f00.obj > $O/head_00442f00.log 2>&1
for a in 00441ee0 00442f00; do
  FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_ab.cpp $O/scr_0043b570_ab.obj > $O/scr_0043b570_ab.log 2>&1
FABLE_ROOT=$A/work/root_gate2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_ctl.cpp $O/ctl_0043b570.obj > $O/ctl_0043b570.log 2>&1
echo JOBDONE > $A/work/cc_i2.done
