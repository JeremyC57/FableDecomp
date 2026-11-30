#!/usr/bin/env bash
# job_i2.sh (HP20): item 2 payloads HEAD v new (4 rows), grades STRICT=0 and strict, then strict leaf on new. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i2; R=$A/rows/i2
python3 -I -B $A/tools/mkpair.py $P 00441870=$R/00441870.cpp 00442980=$R/00442980.cpp 00442190=$R/00442190.cpp 00443080=$R/00443080.cpp > $A/work/mkpair_i2.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i2n 00441870 00442980 00442190 00443080
bash $A/tools/gradepair.sh $P $A/work/g_i2s 00441870 00442980 00442190 00443080
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i2sl/new 00441870 00442980 00442190 00443080
echo JOBDONE > $A/work/job_i2.done
