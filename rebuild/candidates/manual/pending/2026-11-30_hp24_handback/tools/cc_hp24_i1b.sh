#!/usr/bin/env bash
# cc_hp24_i1b.sh (HP24): item 1 after the ctor declaration joined the HP24 opt-in: new 0x004420D0 / 0x00443010 recompiled (root_new1), and the
# RHP20-1 scratch 0x0043B570 with Melee on its header (rows/i1/0043b570_melee.cpp) v its control (HP23's rows/i3/0043b570_gs.cpp copied as
# 0043b570_ctl.cpp), both on root_gate1 (inc_new1 + HP21's waiting NPlayerGui_CDrawHealth.h, HP23 inc_gate3); ctlhead = the control on root_gateh (HEAD + that Health header). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; mkdir -p $O
for a in; do
  FABLE_ROOT=$A/work/root_new1 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/$a.cpp $O/new2_$a.obj > $O/new2_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate1 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/0043b570_melee.cpp $O/scr_0043b570_melee.obj > $O/scr_0043b570_melee.log 2>&1
FABLE_ROOT=$A/work/root_gate1 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/0043b570_ctl.cpp $O/ctl_0043b570.obj > $O/ctl_0043b570.log 2>&1
FABLE_ROOT=$A/work/root_gateh timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/0043b570_ctl.cpp $O/ctlhead_0043b570.obj > $O/ctlhead_0043b570.log 2>&1
echo JOBDONE > $A/work/cc_i1b.done
