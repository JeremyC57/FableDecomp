#!/usr/bin/env bash
# cc_hp24_i2c.sh (HP24): item 2 after the final header text (protected members, Update / Draw declarations, the flat-header opt-in guard):
# new 0x00443CF0 / 0x00444E90 (root_new2) and the MiniMap scratch 0x0043B570 (root_gate2) recompiled as *2 objects. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2
for a in 00443cf0 00444e90; do
  FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/$a.cpp $O/new2_$a.obj > $O/new2_$a.log 2>&1
done
FABLE_ROOT=$A/work/root_gate2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_mm.cpp $O/scr2_0043b570_mm.obj > $O/scr2_0043b570_mm.log 2>&1
echo JOBDONE > $A/work/cc_i2c.done
