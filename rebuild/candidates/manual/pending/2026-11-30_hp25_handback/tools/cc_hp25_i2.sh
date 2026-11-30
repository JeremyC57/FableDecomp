#!/usr/bin/env bash
# cc_hp25_i2.sh (HP25): item 2 / item 1 gate objects: HEAD 0x0043B570 (root_head), scratch ctl / full (root_new2). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/43/CPlayerGui_CPlayerGui_0043b570.cpp $O/head_0043b570.obj > $O/head_0043b570.log 2>&1
for a in ctl full; do
  FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570_$a.cpp $O/scr_$a.obj > $O/scr_$a.log 2>&1
done
echo JOBDONE > $A/work/cc_i2.done
