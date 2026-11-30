#!/usr/bin/env bash
# job_hp22_i1.sh (HP22): item 1: HEAD + new 0x00646567 objects, then payloads and grades STRICT=0 / strict HEAD v new and strict leaf new
# for the 4 unit rows (0x00443140 0x00443BB0 0x00444D70 0x00646567). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
O=$A/work/obj_i1; R=$A/rows/i1; a=00646567
s=$(awk -F'\t' -v a=$a '$1==a{print $3}' $A/work/cat.tsv)
FABLE_ROOT=$A/work/root_head timeout 900 python3 -I -B $A/tools/ccl.py rebuild/src/compiled/$s $O/head_$a.obj > $O/head_$a.log 2>&1
FABLE_ROOT=$A/work/root_new timeout 900 python3 -I -B $A/tools/ccl.py $R/$a.cpp $O/new_$a.obj > $O/new_$a.log 2>&1
P=$A/work/pay_i1
python3 -I -B $A/tools/mkpair.py $P 00443140=$R/00443140.cpp 00443bb0=$R/00443bb0.cpp 00444d70=$R/00444d70.cpp 00646567=$R/00646567.cpp > $A/work/mkpair_i1.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i1n 00443140 00443bb0 00444d70 00646567
bash $A/tools/gradepair.sh $P $A/work/g_i1s 00443140 00443bb0 00444d70 00646567
LANDVERIFY_STRICT_LEAF=1 STRICT=0 ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $P/new $A/work/g_i1sl/new 00443140 00443bb0 00444d70 00646567
echo JOBDONE > $A/work/job_i1.done
