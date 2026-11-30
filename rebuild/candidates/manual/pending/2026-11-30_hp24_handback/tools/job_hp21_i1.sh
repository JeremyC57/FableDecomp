#!/usr/bin/env bash
# job_hp21_i1.sh (HP21): item 1 (0x00724010) objects HEAD (root_head, landed source) and new (root_new, rows/i1), then payloads and
# grades STRICT=0 / strict HEAD v new, strict leaf on new. Sequential, one job. FABLE_HDR_OVERLAY unset: the new side compiles through root_new.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; mkdir -p $O
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/00/72/CTCPhysicsStandard_OnCreate_00724010.cpp $O/head_00724010.obj > $O/head_00724010.log 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $A/rows/i1/00724010.cpp $O/new_00724010.obj > $O/new_00724010.log 2>&1
P=$A/work/pay_i1
python3 -I -B $A/tools/mkpair.py $P 00724010=$A/rows/i1/00724010.cpp > $A/work/mkpair_i1.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i1n 00724010
bash $A/tools/gradepair.sh $P $A/work/g_i1s 00724010
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i1sl/new 00724010
echo JOBDONE > $A/work/job_i1.done
