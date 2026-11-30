#!/usr/bin/env bash
# job_i2.sh (HP19): item 2 payloads HEAD v new of 0x0057D8BE, grades STRICT=0 and strict, then HEAD census objects for the link. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP19
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i2; R=$A/rows/i2
python3 -I -B $A/tools/mkpair.py $P 0057d8be=$R/0057d8be.cpp > $A/work/mkpair_i2.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i2n 0057d8be
bash $A/tools/gradepair.sh $P $A/work/g_i2s 0057d8be
printf "00437920\n00437930\n0040f020\n006804c0\n00832260\n0093ef30\n005aceda\n00625af0\n005cd4c4\n005cda50\n0079f970\n00659625\n0057aad9\n0057cae9\n007b7cd0\n006869d0\n00410de0\n" > $A/work/cen_i2.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census2 $A/work/cen_i2.txt > $A/work/census_i2.out 2>&1
echo JOBDONE > $A/work/job_i2.done
