#!/usr/bin/env bash
# job_i1.sh: item 1 payloads HEAD v new, then grades STRICT=0, strict, and the owner under strict leaf (new). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
P=$A/work/pay_i3b; R=$A/rows/i3
python3 -I -B $A/tools/mkpair.py $P 0057d8be=$R/0057d8be.cpp > $A/work/mkpair_i3b.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i3bn 0057d8be
bash $A/tools/gradepair.sh $P $A/work/g_i3bs 0057d8be
echo JOBDONE > $A/work/job_i3b.done
