#!/usr/bin/env bash
# cc_hp25_i2b.sh (HP25): item 2: cl /Zs of the landed 0x0043B570 test on root_head and root_new2 (ruling D1: clang reads TOOLCHAIN_ONLY), then the
# final row text rows/i2/0043b570.cpp on root_new2 (objeq against the scratch scr_full). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; T=rebuild/tests/00/43/CPlayerGui_CPlayerGui_0043b570_test.cpp
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py $T $O/zs_test_head.obj /Zs > $A/work/pre_i2_zs_head.log 2>&1
FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $T $O/zs_test_new.obj /Zs > $A/work/pre_i2_zs_new.log 2>&1
FABLE_ROOT=$A/work/root_new2 timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i2/0043b570.cpp $O/new_0043b570.obj > $O/new_0043b570.log 2>&1
echo JOBDONE > $A/work/cc_i2b.done
