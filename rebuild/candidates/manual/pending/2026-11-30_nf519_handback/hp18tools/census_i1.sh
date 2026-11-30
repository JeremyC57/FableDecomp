#!/usr/bin/env bash
# census_i1.sh: item 1 HEAD census objects (catalog flags) for pk and the definer link. One sequential job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
printf "009e81e0\n009e84d0\n00677740\n00678760\n005663c0\n00686240\n005dc8b0\n005dca60\n0040f7b0\n0040f7e0\n009ba900\n009ba6f0\n0099f690\n009ba650\n009e5170\n009baa90\n00816000\n00816150\n" > $A/work/cen_i1.txt
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census $A/work/cen_i1.txt > $A/work/census_i1.out 2>&1
echo CDONE >> $A/work/census_i1.out
