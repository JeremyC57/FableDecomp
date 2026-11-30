#!/usr/bin/env bash
# cc_hp24_i2b.sh (HP24): item 2 RHP20-1 scratch 0x0043B570 with MiniMap on its new header (rows/i2/0043b570_mm.cpp; the control is item 1's
# rows/i1/0043b570_ctl.cpp, obj_i1/ctl_0043b570.obj) on root_gate2 (inc_new2 + HP21's waiting NPlayerGui_CDrawHealth.h).
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2
FABLE_ROOT=$A/work/root_gate2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_mm.cpp $O/scr_0043b570_mm.obj > $O/scr_0043b570_mm.log 2>&1
echo JOBDONE > $A/work/cc_i2b.done
