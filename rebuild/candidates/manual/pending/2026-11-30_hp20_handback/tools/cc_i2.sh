#!/usr/bin/env bash
# cc_i2.sh (HP19): item 2 objects HEAD v new of 0x0057D8BE (default flags; HEAD root / new root). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP20
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/57/CTCHeroStats_AddRenown_0057d8be.cpp $O/head_0057d8be.obj > $O/head.log 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0057d8be.cpp $O/new_0057d8be.obj > $O/new.log 2>&1
echo CCDONE >> $O/new.log
