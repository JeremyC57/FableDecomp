#!/usr/bin/env bash
# census_i3.sh (HP19): item 3 HEAD census objects (catalog flags). One sequential job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP20
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/census3 $A/work/cen_i3.txt > $A/work/census_i3.out 2>&1
echo CDONE >> $A/work/census_i3.out
