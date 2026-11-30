#!/usr/bin/env bash
# job_hp24_i2.sh (HP24): item 2: vt7 on the four row objects, payloads (mkpair) and grades STRICT=0 / strict HEAD (root_head) v new (root_new2),
# strict leaf new. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i2; R=$A/rows/i2
python3 -I -B $A/tools/vt7.py $O/head_00443cf0.obj $O/head_00444e90.obj $O/new2_00443cf0.obj $O/new2_00444e90.obj > $A/evidence/i2/vt7b.txt 2>&1
P=$A/work/pay_i2
python3 -I -B $A/tools/mkpair.py $P 00443cf0=$R/00443cf0.cpp 00444e90=$R/00444e90.cpp > $A/work/mkpair_i2.log 2>&1
STRICT=0 ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i2n/head 00443cf0 00444e90
STRICT=0 ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2n/new 00443cf0 00444e90
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $P/head $A/work/g_i2s/head 00443cf0 00444e90
ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2s/new 00443cf0 00444e90
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new2 bash $A/tools/grade.sh $P/new $A/work/g_i2sl/new 00443cf0 00444e90
echo JOBDONE > $A/work/job_i2.done
