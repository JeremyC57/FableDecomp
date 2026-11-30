#!/usr/bin/env bash
# census_i3b.sh (HP19): HEAD census objects of the CDrawStatUpdates text namers (catalog flags), then the payload pair + grades of
# 0x00441B90 / 0x00442CC0. One sequential job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census3 $A/work/cen_i3b.txt > $A/work/census_i3b.out 2>&1
P=$A/work/pay_i3; R=$A/rows/i3
python3 -I -B $A/tools/mkpair.py $P 00441b90=$R/00441b90.cpp 00442cc0=$R/00442cc0.cpp > $A/work/mkpair_i3.log 2>&1
STRICT=0 bash $A/tools/gradepair.sh $P $A/work/g_i3n 00441b90 00442cc0
bash $A/tools/gradepair.sh $P $A/work/g_i3s 00441b90 00442cc0
echo JOBDONE > $A/work/census_i3b.done
