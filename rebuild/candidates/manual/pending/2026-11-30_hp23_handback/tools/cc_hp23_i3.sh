#!/usr/bin/env bash
# cc_hp23_i3.sh (HP23): item 3 deciding objects: HEAD (root_head) v new (root_new3) 0x00444ED0 / 0x00445390, and the RHP20-1 scratch 0x0043B570
# with GuildSeal on its header (rows/i3/0043b570_gs.cpp) v its control (item 2's scratch rows/i2/0043b570_ab.cpp), both on root_gate3
# (inc_head + both HP23 drawer opt-ins + HP21's waiting NPlayerGui_CDrawHealth.h). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i3; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/NPlayerGuiCDrawGuildSeal_CDrawGuildSeal_00444ed0.cpp $O/head_00444ed0.obj > $O/head_00444ed0.log 2>&1
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/44/CLandscapeBackgroundPatch_vectordeletingdestructor_00445390.cpp $O/head_00445390.obj > $O/head_00445390.log 2>&1
for a in 00444ed0 00445390; do
  FABLE_ROOT=$A/work/root_new3 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i3/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate3 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i3/0043b570_gs.cpp $O/scr_0043b570_gs.obj > $O/scr_0043b570_gs.log 2>&1
FABLE_ROOT=$A/work/root_gate3 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_ab.cpp $O/ctl_0043b570.obj > $O/ctl_0043b570.log 2>&1
echo JOBDONE > $A/work/cc_i3.done
