#!/usr/bin/env bash
# cen_hp25_1.sh (HP25): HEAD census objects (root_head) of the CDrawQuestInfo text namers (143), the CDrawNPCName text namers (13) and the
# binders / definers 0x0042AB73, 0x00441140, 0x00440C40, 0x00445370, 0x00445470. One sequential job.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $A/work/cen1 $A/work/cen1_set.txt > $A/work/cen1.out 2>&1
echo JOBDONE > $A/work/cen1.done
