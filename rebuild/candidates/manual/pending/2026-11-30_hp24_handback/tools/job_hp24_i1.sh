#!/usr/bin/env bash
# job_hp24_i1.sh (HP24): item 1: vt7 on the four row objects, payloads (mkpair) and grades STRICT=0 / strict HEAD (root_head) v new (root_new1),
# strict leaf new. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; R=$A/rows/i1
python3 -I -B $A/tools/vt7.py $O/head_004420d0.obj $O/head_00443010.obj $O/new2_004420d0.obj $O/new2_00443010.obj > $A/evidence/i1/vt7.txt 2>&1
P=$A/work/pay_i1
python3 -I -B $A/tools/mkpair.py $P 004420d0=$R/004420d0.cpp 00443010=$R/00443010.cpp > $A/work/mkpair_i1.log 2>&1
STRICT=0 ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i1n/head 004420d0 00443010
STRICT=0 ROOTDIR=$A/work/root_new1 bash $A/tools/grade.sh $P/new $A/work/g_i1n/new 004420d0 00443010
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i1s/head 004420d0 00443010
ROOTDIR=$A/work/root_new1 bash $A/tools/grade.sh $P/new $A/work/g_i1s/new 004420d0 00443010
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new1 bash $A/tools/grade.sh $P/new $A/work/g_i1sl/new 004420d0 00443010
echo JOBDONE > $A/work/job_i1.done
