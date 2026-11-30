#!/usr/bin/env bash
# job_i1.sh: item 1 payloads HEAD v new, then grades STRICT=0, strict, and the owner under strict leaf (new). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i1; R=$A/rows/i1
python3 -I -B $A/tools/mkpair.py $P 00816000=$R/00816000.cpp 00816150=$R/00816150.cpp 0040f7e0=$R/0040f7e0.cpp,$R/0040f7e0_test.cpp > $A/work/mkpair_i1.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i1n 00816000 00816150 0040f7e0
bash $A/tools/gradepair.sh $P $A/work/g_i1s 00816000 00816150 0040f7e0
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i1sl/new 0040f7e0
echo JOBDONE > $A/work/job_i1.done
