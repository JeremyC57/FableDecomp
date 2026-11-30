#!/usr/bin/env bash
# job_hp22_i1b.sh (HP22): item 1, 0x00646567 regraded with its R490-3 test edit (rows/i1/00646567_test.cpp): STRICT=0 / strict HEAD v new,
# strict leaf new. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
R=$A/rows/i1; P=$A/work/pay_i1b
python3 -I -B $A/tools/mkpair.py $P 00646567=$R/00646567.cpp,$R/00646567_test.cpp > $A/work/mkpair_i1b.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i1bn 00646567
bash $A/tools/gradepair.sh $P $A/work/g_i1bs 00646567
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i1bsl/new 00646567
echo JOBDONE > $A/work/job_i1b.done
