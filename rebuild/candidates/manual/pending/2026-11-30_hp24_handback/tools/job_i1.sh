#!/usr/bin/env bash
# job_i1.sh (HP19): item 1 payloads HEAD v new of 0x00686240, grades STRICT=0 and strict, then the HEAD census objects for the link. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i1; R=$A/rows/i1
python3 -I -B $A/tools/mkpair.py $P 00686240=$R/00686240.cpp,$R/00686240_test.cpp > $A/work/mkpair_i1.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i1n 00686240
bash $A/tools/gradepair.sh $P $A/work/g_i1s 00686240
printf "0040f7b0\n005663c0\n005dc8b0\n005dca60\n006159a0\n00678760\n009e81e0\n009e84d0\n0040f7e0\n00816000\n00816150\n009e5170\n009ba900\n009baa90\n0099f690\n009ba650\n009ba6f0\n009ba790\n004115a0\n0099eae0\n009e2590\n" > $A/work/cen_i1.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census $A/work/cen_i1.txt > $A/work/census_i1.out 2>&1
echo JOBDONE > $A/work/job_i1.done
